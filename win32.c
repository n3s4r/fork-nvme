#include <windows.h> // The main header for the Win32 API

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // The MessageBox function is a direct Win32 API call.
    MessageBox(
        NULL,                 // Handle to the owner window (NULL means no owner)
        "Hello from C code on Windows XP!", // The message text
        "Windows XP C Example", // The dialog box title
        MB_OK | MB_ICONINFORMATION // A style flag for an 'OK' button and 'i' icon
    );

    return 0; // Standard return value for successful execution
}