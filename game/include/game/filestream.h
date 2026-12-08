#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/stream.h"
#include "game/string.h"
#include "game/archive.h"
#include "game/pools.h"

struct FileStream;
struct GameReadersStorage;

class StreamSystem
{
public:
    u16 capacity;
    u16 growth;
    u16 used;
    u16 firstFree;
    s16* links;
    FileStream** streams;
    const GccVTableEntry* vtable;
    s32 state;
    s32 unused18;

    static StreamSystem* Construct(StreamSystem* system, u16 capacity) RETAIL(FUN_002ae608);
    void Destroy(u32 flags) RETAIL(FUN_002ae6f0);
    u16 Add(FileStream** stream) RETAIL(FUN_002ae760);
    u16 Allocate() RETAIL(FUN_002ae820);
    void Free(s32 slot) RETAIL(FUN_002ae7f8);
    void Grow() RETAIL(FUN_002abca8);
};
CHECK_SIZE(StreamSystem, 0x1C);
CHECK_OFFSET(StreamSystem, vtable, 0x10);

union FileStreamFlags
{
    u16 value;
    struct
    {
        u16 reading : 1;
        u16 hasBuffer : 1;
        u16 buffered : 1;
        u16 unused3 : 13;
    };
};
CHECK_SIZE(FileStreamFlags, 2);

struct FileStream
{
    enum ArchiveState : u8
    {
        NoArchive = 0,
        OpeningTable = 1,
        OpeningData = 2,
        Archived = 3,
        ClosingArchive = 4,
    };

    u8 channel;
    u8 archiveState;
    FileStreamFlags flags;
    StreamSystem* system;
    u32 readerSize;
    u32 readerStart;
    u8* pending;
    MemoryStream* reader;
    u32 pendingSize;
    String path;
    s32 file;
    u32 start;
    u32 size;
    String archivePath;
    s32 archiveFile;
    Archive* archive;
};
CHECK_SIZE(FileStream, 0x48);
CHECK_OFFSET(FileStream, flags, 2);
CHECK_OFFSET(FileStream, path, 0x1C);
CHECK_OFFSET(FileStream, archive, 0x44);

struct SoundBankFiles
{
    u8* header;
    s32 samples;
};
CHECK_SIZE(SoundBankFiles, 8);

extern "C"
{
    extern StreamSystem* g_StreamSystem RETAIL(G_SomeUnkStruct_27);

    s32 InitStreamSystem(s32 channels) RETAIL(FUN_002adde0);
    s32 UpdateStreamSystem(StreamSystem* system) RETAIL(FUN_002abb48);
    u32 StreamFreeBufferMemory() RETAIL(FUN_002ae138);

    FileStream* OpenFileStream(StreamSystem* system, u32 bufferSize, u32 location, u32 used) RETAIL(FUN_002aded0);
    void CloseFileStream(StreamSystem* system, FileStream* stream) RETAIL(FUN_002adfd0);
    void FileStreamAttachBuffer(FileStream* stream, u32 size, u32 location, u32 used) RETAIL(FUN_002ae048);
    void FileStreamDetachBuffer(FileStream* stream) RETAIL(FUN_002ae0e8);
    void FileStreamRelease(FileStream* stream) RETAIL(FUN_002ad808);

    bool FileStreamOpen(FileStream* stream, const char* path) RETAIL(FUN_002ab3a8);
    void FileStreamClose(FileStream* stream) RETAIL(FUN_002ad860);
    void FileStreamOpenArchive(FileStream* stream, const char* path, s32 readNow, GameReadersStorage* storage)
        RETAIL(FUN_002adc10);

    bool FileStreamRead(FileStream* stream, u32 offset, u32 size, u8* destination, s32 wait, u32* read) RETAIL(FUN_002ab500);
    s32 FileStreamReadSoundBank(FileStream* stream, u32 bank, u32 offset, u32 size, s32 wait) RETAIL(FUN_002ad930);
    bool FileStreamPoll(FileStream* stream) RETAIL(FUN_002ad990);
    void FileStreamWait(FileStream* stream) RETAIL(FUN_002ada20);

    void FileStreamStartRead(FileStream* stream, u32 offset, u32 size, u8* destination) RETAIL(FUN_002ae228);
    void FileStreamStartSoundBankRead(FileStream* stream, u32 bank, u32 offset, u32 size) RETAIL(FUN_002ae2e8);
    s32 FileStreamWaitRead(FileStream* stream) RETAIL(FUN_002ae2b0);
    bool FileStreamIsReading(FileStream* stream) RETAIL(FUN_002ae370);

    void FileStreamCreateReader(FileStream* stream, u32 size) RETAIL(FUN_002adad8);
    void FileStreamEmptyReader(FileStream* stream) RETAIL(FUN_002adb68);
    void FileStreamDestroyReader(FileStream* stream) RETAIL(FUN_002adbc0);

    void LoadSoundBank(SoundBankFiles* bank, const char* name) RETAIL(FUN_002ab9e0);
}
