#!/bin/bash
# Lets the program that starts Wine choose the picture in the Dock: APP_ICON_PNG is the Windows path of a square PNG.
set -euo pipefail
source "$(dirname "$0")/env.sh"
f="$WORK/sources/wine/dlls/winemac.drv/dllmain.c"
grep -q APP_ICON_PNG "$f" && exit 0
perl -0pi -e 's|(static NTSTATUS WINAPI macdrv_app_icon\(void \*arg, ULONG size\)\n\{.*?    count = 0;\n)|$1
    /* A picture chosen by the program that starts Wine goes before the icon of the Windows program. */
    {
        static BYTE *png;
        static DWORD png_size;
        WCHAR path[MAX_PATH];
        DWORD len = GetEnvironmentVariableW(L"APP_ICON_PNG", path, ARRAYSIZE(path));
        if (!png && len && len < ARRAYSIZE(path))
        {
            HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, 0);
            if (file != INVALID_HANDLE_VALUE)
            {
                DWORD total = GetFileSize(file, NULL), got = 0;
                BYTE *data = total > 24 && total < 0x1000000 ? HeapAlloc(GetProcessHeap(), 0, total) : NULL;
                if (data && ReadFile(file, data, total, &got, NULL) && got == total) { png = data; png_size = total; }
                else HeapFree(GetProcessHeap(), 0, data);
                CloseHandle(file);
            }
        }
        if (png)
        {
            memset(&entries[0], 0, sizeof(entries[0]));
            entries[0].width = (png[18] << 8) + png[19];
            entries[0].height = (png[22] << 8) + png[23];
            entries[0].size = png_size;
            entries[0].png = (UINT_PTR)png;
            return NtCallbackReturn(entries, sizeof(entries[0]), 0);
        }
    }
|s' "$f"
grep -q APP_ICON_PNG "$f"
