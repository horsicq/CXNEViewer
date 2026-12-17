/* Copyright (c) 2026 hors<horsicq@gmail.com>. SPDX-License-Identifier: MIT */
/* cxneviewer-tui: the terminal viewer. */
#include "app.h"

#include <xxformatviewer/xxfv_console.h>
#include <xxformatviewer/xxfv_shell.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char **argv)
{
    int count = 0, result;
    char **arguments = xxfv_utf8_arguments(argc, argv, &count);
#ifdef _WIN32
    HANDLE input = INVALID_HANDLE_VALUE, output = INVALID_HANDLE_VALUE;
    HANDLE saved_input = GetStdHandle(STD_INPUT_HANDLE), saved_output = GetStdHandle(STD_OUTPUT_HANDLE);
    int i;
    for (i = 1; i < count; ++i) {
        if (!strcmp(arguments[i], "--smoke-test")) {
            /* A headless ConPTY supplies console devices. Keep CRT stdout
             * redirected to the harness while the backend uses console APIs. */
            input = CreateFileW(L"CONIN$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
            output = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
            if (input != INVALID_HANDLE_VALUE && output != INVALID_HANDLE_VALUE) {
                SetStdHandle(STD_INPUT_HANDLE, input);
                SetStdHandle(STD_OUTPUT_HANDLE, output);
            }
            break;
        }
    }
#endif
    result = xxfv_shell_run(&cxneviewer_app, count, arguments, XXWIDGETS_BACKEND_TUI);
#ifdef _WIN32
    SetStdHandle(STD_INPUT_HANDLE, saved_input);
    SetStdHandle(STD_OUTPUT_HANDLE, saved_output);
    if (input != INVALID_HANDLE_VALUE) CloseHandle(input);
    if (output != INVALID_HANDLE_VALUE) CloseHandle(output);
#endif
    xxfv_free_arguments(arguments, argv);
    return result;
}
