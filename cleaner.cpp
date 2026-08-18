#include <windows.h>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <conio.h>

void clearScreen()
{
    system("cls");
}

void deleteFolderContents(const std::string& folder)
{
    std::string searchPath = folder + "\\*";

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);

    if (hFind == INVALID_HANDLE_VALUE)
        return;

    do
    {
        std::string name = findData.cFileName;

        if (name == "." || name == "..")
            continue;

        std::string fullPath = folder + "\\" + name;

        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            deleteFolderContents(fullPath);

            SetFileAttributesA(fullPath.c_str(), FILE_ATTRIBUTE_NORMAL);
            RemoveDirectoryA(fullPath.c_str());
        }
        else
        {
            SetFileAttributesA(fullPath.c_str(), FILE_ATTRIBUTE_NORMAL);

            DeleteFileA(fullPath.c_str());
        }

    } while (FindNextFileA(hFind, &findData));

    FindClose(hFind);
}

void startDiskCleanup()
{
    ShellExecuteA(
        NULL,
        "open",
        "cleanmgr.exe",
        "/VERYLOWDISK /D C:",
        NULL,
        SW_SHOWNORMAL
    );
}

void loadingBar()
{
    const int width = 18;

    for (int i = 0; i <= 100; i++)
    {
        int filled = (i * width) / 100;

        std::cout << "\r  [";

        for (int j = 0; j < width; j++)
        {
            if (j < filled)
                std::cout << "=";
            else
                std::cout << " ";
        }

        std::cout << "] " << i << "%";
        std::cout.flush();

        std::this_thread::sleep_for(
            std::chrono::milliseconds(20)
        );
    }

    std::cout << std::endl;
}

void startCleaning()
{
    clearScreen();

    std::cout << R"(
   _____ _      ______          _   _ _____ _   _  _____
  / ____| |    |  ____|   /\   | \ | |_   _| \ | |/ ____|
 | |    | |    | |__     /  \  |  \| | | | |  \| | |  __
 | |    | |    |  __|   / /\ \ | . ` | | | | . ` | | |_ |
 | |____| |____| |____ / ____ \| |\  |_| |_| |\  | |__| |
  \_____|______|______/_/    \_\_| \_|_____|_| \_|\_____|

)";

    char tempPath[MAX_PATH];

    DWORD length = GetTempPathA(
        MAX_PATH,
        tempPath
    );

    if (length > 0 && length < MAX_PATH)
    {
        deleteFolderContents(tempPath);
    }

    deleteFolderContents(
        R"(C:\Windows\Temp)"
    );

    deleteFolderContents(
        R"(C:\Windows\Prefetch)"
    );

    startDiskCleanup();

    loadingBar();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(500)
    );

    ExitProcess(0);
}

int main()
{
    SetConsoleTitleA("made by zetif");

    while (true)
    {
        clearScreen();

        std::cout << R"(
   _____ _      ______          _   _ ______ _____
  / ____| |    |  ____|   /\   | \ | |  ____|  __ \
 | |    | |    | |__     /  \  |  \| | |__  | |__) |
 | |    | |    |  __|   / /\ \ | . ` |  __| |  _  /
 | |____| |____| |____ / ____ \| |\  | |____| | \ \
  \_____|______|______/_/    \_\_| \_|______|_|  \_\

)";

        std::cout << R"(

 [ 1 ] Start.
 [ 0 ] Exit.

 > )";

        char choice = _getch();

        if (choice == '1')
        {
            startCleaning();
        }
        else if (choice == '0')
        {
            ExitProcess(0);
        }
    }

    return 0;
}
