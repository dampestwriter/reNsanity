#pragma once

#include "common.h"

namespace Platform::Saves
{
enum class Operation : s32
{
    NoStorage = -1,
    None = 0,
    Checking = 1,
    Format = 2,
    CreateSave = 4,
    MeasureSave = 7,
    FindFile = 8,
    Read = 10,
    Write = 11,
};

struct Result
{
    s32 succeeded;
    s32 step;
    s32 error;
};

struct StorageInfo
{
    s32 type;
    s32 freeKilobytes;
    s32 formatted;
};

struct FileEntry
{
    u8 created[8];
    u8 modified[8];
    u32 size;
    u16 attributes;
    u16 reserved0;
    u32 reserved1[2];
    char name[32];
};
CHECK_SIZE(FileEntry, 64);

constexpr s32 StorageMemoryCard = 2;
constexpr s32 ErrorNotEnoughSpace = -3;
constexpr s32 ErrorNoSave = -4;

bool Initialise(const char* region, const char* product);

Operation Update(s32 port, s32 slot, StorageInfo* info);
Result GetResult(Operation operation);

bool Format(s32 port, s32 slot);
bool CreateSave(s32 port, s32 slot, const char* save);
bool MeasureSave(s32 port, s32 slot, const char* save, s32* kilobytes);
bool FindFile(s32 port, s32 slot, const char* file, const char* save, s32* size, FileEntry* entry);
bool Write(s32 port, s32 slot, const char* save, const char* file, const void* data, s32 size);
bool Read(s32 port, s32 slot, const char* save, const char* file, void* buffer, s32 size);

u32 FileKilobytes(u32 size);
u32 SaveBytes(u32 kilobytes, u32 files);
}
