#include "game/objects.h"

#include "game/memory.h"
#include "game/stream.h"

ScriptPack* ConstructScriptPack(ScriptPack* pack)
{
    pack->commands = nullptr;
    pack->count = 0;
    return pack;
}

void DestroyScriptPack(ScriptPack* pack, u32 destroyFlags)
{
    ScriptCommand* commands = pack->commands;
    if (commands != nullptr)
    {
        CallVirtual<void>(commands, commands->vtable, ScriptCommand::DestroySlot, u32{DestroyAndFree});
    }

    if ((destroyFlags & FreeAfterDestroy) != 0)
    {
        MemoryDeallocate2_(pack);
    }
}

void ReadScriptPack(ScriptPack* pack, Stream* stream)
{
    stream->ReadS32(reinterpret_cast<s32*>(&pack->count));
    if (static_cast<u8>(pack->count) != 0)
    {
        pack->commands = ReadCommand(stream);
    }
}
