#include<iostream>
#include<fstream>
#include<string>
#include<memory>
#include<windows.h>
#include<cstdlib>
#include "speak_output.h"
using namespace std;
string getVoiceCommand() {
    // Record with VAD-like behavior
     const char* recCmd ="ffmpeg -y -f dshow -i audio=\"Internal Microphone (Conexant ISST Audio)\" -ac 1 -ar 16000 -t 5 output.wav";
    system(recCmd);

    // Check if output.wav exists and is large enough (e.g., >5KB)
    const char* audioPath = "output.wav";
    HANDLE hFile = CreateFileA(audioPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        return "";
    }
    LARGE_INTEGER size;
    if (!GetFileSizeEx(hFile, &size)) {
        CloseHandle(hFile);
        return "";
    }
    CloseHandle(hFile);

    // If it’s too small, likely no speech captured
    if (size.QuadPart < 5 * 1024) {
        return "";
    }

    // Run whisper.cpp (adjust executable and model path if needed)
    // -otxt writes output.txt, -of output sets base name "output"
    int whRes = system("whisper-cli.exe -m whisper.cpp/models/ggml-base.en.bin output.wav -otxt -of output");
    if (whRes != 0) {
        return "";
    }

    ifstream infile("output.txt");
    if (!infile.is_open()) {
        return "";
    }

    string result, line;
    while (getline(infile, line)) {
        result += line;
        result.push_back(' ');
    }
    infile.close();

    if (!result.empty() && result.back() == ' ')
        result.pop_back();

    return result;

}
