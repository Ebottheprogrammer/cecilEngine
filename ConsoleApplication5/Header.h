#pragma once
#include <iostream>
#include <vector>
#include <Windows.h>
#include <TlHelp32.h>
#include <memoryapi.h>
#include <wchar.h>
#include <thread>
#include <cstdlib>
enum Type {
	int8,
	int16,
	int32,
	int64,
	fp32,
	fp64
};
void GetLongs(std::vector<MEMORY_BASIC_INFORMATION>& mbi, void* handle, std::vector<long long*>& longs, long long input);

void GetInts(std::vector<MEMORY_BASIC_INFORMATION>& mbi, void* handle, std::vector<void*>& ints, unsigned int threadOffset, int input);

void CompareLongs(void* handle, std::vector<long long*>* longs);

void CompareInts(void* handle, std::vector<void*>* ints);

void emplaceToThread(std::vector<std::thread>& threads, Type& t, void* handle, std::vector<MEMORY_BASIC_INFORMATION>& mbi, std::vector<void*>& v,
	int threadCount, int input);
