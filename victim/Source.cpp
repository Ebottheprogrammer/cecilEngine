#include <iostream>
#include <vector>
#include <Windows.h>
#include <memoryapi.h>
#include <TlHelp32.h>
#include <wchar.h>

using std::endl;

void GetLongs(std::vector<MEMORY_BASIC_INFORMATION> mbi, void* handle, std::vector<long long*> longs, long long y) {
    for (int i = 0; i < mbi.size(); i++) {
        for (int j = 0; j < mbi[i].RegionSize; j += 1) {
            long long num;
            void* add = (void*)((char*)mbi[i].BaseAddress + j);
            ReadProcessMemory(handle, (long long*)add, &num, 8, 0); //this function read from mbi.BaseAddress and outputs to &x
            if (num == y) {
                std::cout << num << endl;
                longs.push_back((long long*)add);
            }
        }
    }
}