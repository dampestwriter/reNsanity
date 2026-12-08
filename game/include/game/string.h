#pragma once

#include "abi.h"
#include "common.h"

class Stream;

struct String
{
    char* string;
    s32 length;
    s32 capacity;
};
CHECK_SIZE(String, 0xC);

constexpr s32 StringNotFound = -1;

extern "C"
{
    String* StringConstruct(String* string, const char* text) RETAIL(CopyToString);
    String* StringConstructInteger(String* string, s32 value) RETAIL(FUN_00202280);
    String* StringConstructNumber(String* string, u32 value) RETAIL(NumberToString);
    String* StringConstructFloat(String* string, f32 value) RETAIL_N32(FloatToString);
    void StringInitialise(String* string, const char* text) RETAIL(FUN_00204b60);
    void StringDestroy(String* string) RETAIL(StringDelete);
    String* StringConstructCopy(String* string, const String* other) RETAIL(FUN_0019ffd0);
    void StringDelete(String* string, u32 flags) RETAIL(FUN_001a0008);

    bool StringReserve(String* string, s32 length) RETAIL(NewString);
    String* StringAssign(String* string, const char* text) RETAIL(CreateStringFromChar);
    void StringAssignPart(String* string, const char* text, s32 length) RETAIL(FUN_00204918);
    String* StringAppend(String* string, const char* text) RETAIL(ConcatenateString);
    void StringPrepend(String* string, const char* text) RETAIL(ReverseStringConcatenation);
    void StringAppendDigits(String* string, u32 value, s32 minimumDigits) RETAIL(FUN_00204378);
    void StringAppendFloat(String* string, f32 value) RETAIL_N32(FUN_00201ef8);
    void StringTruncate(String* string, s32 length) RETAIL(FUN_002048e0);
    void StringToBackslashes(String* string) RETAIL(ForwardToBackSlash);

    s32 StringFind(const String* string, s32 start, const char* text) RETAIL(FUN_00202360);
    bool StringRemove(String* string, const char* text) RETAIL(FUN_002045c0);
    bool StringReplace(String* string, const char* text, const char* replacement) RETAIL(FUN_00204658);
    bool StringLess(const String* first, const String* second);
    bool StringNotEqual(const String* string, const char* text) RETAIL(StringsNotEqual);

    void StringRead(String* string, Stream* stream) RETAIL(GetGameResourceName_);
    void StringWrite(const String* string, Stream* stream) RETAIL(FUN_00204ab0);
}
