// speech_output.cpp
#include <cstdlib>
#include <string>
#include <sstream>
#include "speak_output.h"

using namespace std;

void speak(const string& text) {
    // Escape single quotes for PowerShell
    string escapedText = text;
    size_t pos = 0;
    while ((pos = escapedText.find("'", pos)) != string::npos) {
        escapedText.replace(pos, 1, "''");
        pos += 2;
    }

    // Prepare the PowerShell command
    stringstream command;
    command << "powershell -Command \""
            << "Add-Type -AssemblyName System.Speech; "
            << "(New-Object System.Speech.Synthesis.SpeechSynthesizer).Speak('"
            << escapedText
            << "')\"";

    // Execute it
    system(command.str().c_str());
}
