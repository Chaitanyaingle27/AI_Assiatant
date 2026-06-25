#include "internet-check.h"
#include <windows.h>
#include <wininet.h>
#include<iostream>
using namespace std;

#pragma comment(lib, "wininet.lib")

// Define the flag manually if not available
#ifndef FLAG_ICC_FORCE_CONNECTION
#define FLAG_ICC_FORCE_CONNECTION 0x00000001
#endif

bool isOnline() {
    return InternetCheckConnection(TEXT("http://www.google.com"), FLAG_ICC_FORCE_CONNECTION, 0);
     
}