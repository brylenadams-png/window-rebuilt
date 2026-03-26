#include "Error.h"
#include <fstream>
#include <iostream>



void O(const std::wstring& thing)
{
    std::wofstream outFile("out.txt", std::ios::app); // use wide stream
    if (outFile.is_open()) {
        outFile << thing << std::endl; // newline added
    }
}

void check(HRESULT hr)
{
    if (FAILED(hr))
    {
        LPWSTR msg = nullptr;
        FormatMessageW(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr,
            hr,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPWSTR)&msg,
            0,
            nullptr
        );

        if (msg) {
            O(msg);          // write wide string
            LocalFree(msg);  // free the buffer allocated by FormatMessageW
        }
        PostQuitMessage(0x69); // or exit(), depending on your app
    }
}
void GetError(HRESULT hr) {
    if (FAILED(hr))
    {
        std::wofstream outFile("out.txt", std::ios::app); // use wide stream
        if (outFile.is_open()) {


            LPWSTR buffer = nullptr;

            DWORD size = FormatMessageW(
                FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                nullptr,
                hr,
                MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                (LPWSTR)&buffer,
                0,
                nullptr
            );

            if (size == 0) {
                outFile << L"Unknown error code: 0x" + std::to_wstring(hr);
            }

            std::wstring message(buffer, size);

            // Remove trailing newline characters (optional)
            while (!message.empty() && (message.back() == L'\r' || message.back() == L'\n')) {
                message.pop_back();
            }

            LocalFree(buffer);
            outFile << message << "\n";
        }
        PostQuitMessage(0x69);
    }
}