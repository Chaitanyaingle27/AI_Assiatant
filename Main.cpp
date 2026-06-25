#include <iostream>
#include <string>
#include<fstream>
#include "speak_output.h"
#include "command-parser.h"
#include "internet-check.h"
#include "voicetotext.h"
#include "ai2.h"
// #include "db_logger.h"
using namespace std;

int main() {
    while(true)
    {
    if(isOnline== 0)
    {
        cout<<"Device Offline! Connect To Internet First."<<endl;
    }
    cout << "Listening for command...\n";
    speak("Listening for your command");
    string command;
    command=getVoiceCommand();
    if (command.empty()) {
         speak("I didn't catch audio command, please enter a text command");
        cout << "enter command : ";
        getline(cin, command);
    }

    cout << "You said: " << command << endl;
    speak("You said " + command);
    if (command == "exit" || command == "stop") break;
    string response = ask(command);
    cout<<response<<endl;
    speak(response);
    }
    return 0;
}

