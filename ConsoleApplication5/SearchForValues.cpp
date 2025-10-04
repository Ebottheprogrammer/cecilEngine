#include "Header.h"

using std::endl;

void GetLongs(std::vector<MEMORY_BASIC_INFORMATION>& mbi, void* handle, std::vector<long long*>& longs, long long input) {
    for (int i = 0; i < mbi.size(); i++) {
        for (int j = 0; j < mbi.at(i).RegionSize; j += 1) {
            long long num;
            void* add = (void*)((char*)mbi.at(i).BaseAddress + j);
            ReadProcessMemory(handle, add, &num, 8, 0); //this function read from mbi.BaseAddress and outputs to &x
            if (num == input) {
                std::cout << num << endl;
                longs.push_back((long long*)add);
            }
        }
    }
}

void GetInts(std::vector<MEMORY_BASIC_INFORMATION>& mbi, void* handle, std::vector<void*>& ints, unsigned int threadOffset, int input) {
	unsigned int numThreads = std::thread::hardware_concurrency();
	
	//std::cout << "Watchu looking for: "; std::cin >> input; std::cout << endl;
	for (int i = 0; i < mbi.size(); i++) {
		for (unsigned int j = threadOffset; j < mbi.at(i).RegionSize; j += numThreads) {
			int num;
			void* add = (void*)((char*)mbi.at(i).BaseAddress + j);
			ReadProcessMemory(handle, add, &num, 4, 0);
			if (num == input) {
				ints.push_back((int*)add);
			}
		}
	}
}

void CompareLongs(void* handle, std::vector<long long*>* longs) {
	long long y;
    std::cin >> y;
    for (int i = 0; i < longs->size(); i++) {
        long long num;
        ReadProcessMemory(handle, longs->at(i), &num, 8, 0);
        if (num != y) {
            longs->erase(longs->begin() + i);
            i--;
        }
    }
}

void CompareInts(void* handle, std::vector<void*>* ints) {
	int y;
	std::cout << "Enter value to compare: ";std::cin >> y;
	for (int i = 0; i < ints->size(); i++) {
		int num;
		ReadProcessMemory(handle, ints->at(i), &num, 4, 0);
		if (num != y) {
			ints->erase(ints->begin() + i);
			i--;
		}
	}
}