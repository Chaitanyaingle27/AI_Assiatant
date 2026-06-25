:: Build AI1 (original)
g++ AI1.cpp voicetotext.cpp internet-check.cpp speak_output.cpp -o AI1 -lwininet

:: Build ai2 using MSYS2 mingw-w64 toolchain and link libcurl + Windows deps
:: Adjust the MSYS2 path below if your MSYS2 is installed elsewhere.
::"D:/msys64/mingw64/bin/g++.exe" ai2.cpp -o ai2.exe -ID:/msys64/mingw64/include -LD:/msys64/mingw64/lib -lcurl -lws2_32 -lcrypt32 -lssl -lcrypto -lz

pause