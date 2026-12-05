#pragma once

using char_type = char;

[[noreturn]] void ALIVE_FATAL(const char_type* fmt, ...);
void SetFatalErrorObserver(void (*observer)(void*, const char*), void* context);
void NotifyFatalErrorObserver(const char* diagnostic);
