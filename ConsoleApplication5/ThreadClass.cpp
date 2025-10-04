#include "Header.h"

void emplaceToThread(std::vector<std::thread>& threads, Type& t, void* handle, std::vector<MEMORY_BASIC_INFORMATION>& mbi, std::vector<void*>& v,
	int threadCount, int input) {
	if (t == int32) {
		std::cout << "uingrenioe";
		for (unsigned int i = 0; i < threadCount; i++) {
			threads.emplace_back(GetInts, std::ref(mbi), handle, std::ref(v), i, input);
		}
		for (unsigned int i = 0; i < threads.size(); i++) {
			threads.at(i).join();
		}
	}
}
