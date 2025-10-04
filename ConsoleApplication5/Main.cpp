#include "Header.h"
#include "ThreadClass.h"

using std::endl;

SYSTEM_INFO sysinfo = {};



unsigned long findPidByName(const wchar_t* name) {
    void* h;
    PROCESSENTRY32W singleProcess;
    h = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    singleProcess.dwSize = sizeof(PROCESSENTRY32W);
    
    do {
        if (wcscmp(singleProcess.szExeFile,name) == 0) {
            unsigned long pid = singleProcess.th32ProcessID;
            CloseHandle(h);
            return pid;
        }
    } while (Process32NextW(h, &singleProcess));
    CloseHandle(h);

}
    
void scanPages(void* handle, std::vector<MEMORY_BASIC_INFORMATION>& meminfo) {


    MEMORY_BASIC_INFORMATION mbi;

    void* currentAdd = 0;

    while (true) {
        unsigned long long readBytes = VirtualQueryEx(handle, currentAdd, &mbi, sizeof(MEMORY_BASIC_INFORMATION));
        
        if (!readBytes) {
            std::cout << endl << endl << endl;
            return;
        }

        currentAdd = (char*)mbi.BaseAddress + mbi.RegionSize;

        if (mbi.State == MEM_COMMIT) {
            if (mbi.Protect == PAGE_READWRITE) {
                std::cout << mbi.BaseAddress << endl << mbi.RegionSize << endl << mbi.RegionSize / sysinfo.dwPageSize << endl;
                meminfo.push_back(mbi);
            }
        }
    }
}

Type changeType() {
	int in;
	std::cout << "1. byte" << endl;
	std::cout << "2. int16" << endl;
	std::cout << "3. int32" << endl;
	std::cout << "4. int64" << endl;
	std::cout << "5. fp32" << endl;
	std::cout << "6. fp64" << endl << endl;
	std::cin >> in;
	
	switch (in) {
	case 1:
		return int8;
	case 2:
		return int16;
	case 3:
		return int32;
	case 4:
		return int64;
	case 5:
		return fp32;
	case 6:
		return fp64;
	default:
		std::cout << "enter a valid option" << endl;
		break;
	}

}
std::string returnTypeAsString(Type t) {
	if (t == int8) {
		return "int8";
	}
	if (t == int16) {
		return "int16";
	}
	if (t == int32) {
		return "int32";
	}
	if (t == int64) {
		return "int64";
	}
	if (t == fp32) {
		return "fp32";
	}
	if (t == fp64) {
		return "fp64";
	}
}



int main() {
	GetSystemInfo(&sysinfo);
	std::vector<std::thread> threads;
	const wchar_t* gameName = L"ac_client.exe";
	void* handle = OpenProcess(PROCESS_ALL_ACCESS, 0, findPidByName(gameName));
	if (handle == 0) {
		return 1;
	}
	int input;
	Type type = int32;
	std::vector<MEMORY_BASIC_INFORMATION> mbi;
	scanPages(handle, mbi);
	std::vector<void*> vointers;
	int threadCount = std::thread::hardware_concurrency();

	while (true) {
		std::cout<< "Select options" << endl;
		std::cout << "type: " << returnTypeAsString(type) << endl;
		std::cout << "size: " << vointers.size() << endl;
		std::cout << "1. search for new value" << endl;
		std::cout << "2. next scan" << endl;
		std::cout << "3. enter value at index" << endl;
		std::cout << "4. change type" << endl;
		std::cout << "5. exit" << endl << endl;
		std::cin >> input;

		if (input == 1) {

			std::cout << "Number youre looking for: ";
			std::cin >> input;
			emplaceToThread(threads, type, handle, mbi, vointers, threadCount, input);
			
		}
		else if (input == 2) {
			CompareInts(handle, &vointers);
		}
		else if (input == 3) {
			int x;
			std::cout << "which index: ";
			std::cin >> input;
			std::cout << "what do you want: ";
			std::cin >> x;

			WriteProcessMemory(handle, vointers.at(input), &x, sizeof(x), 0);

		}
		else if (input == 4) {
			type = changeType();
		}
		else if (input == 5) {
			break;
		}
		else{
			std::cout << "enter a valid option" << endl;
		}


	}

	
}