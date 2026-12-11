#pragma once

#include <cstdlib>

// Shared by the allow_call tests. These need external linkage and mustn't be
// inlined or tail-called, so they appear by name in the stack above malloc.
namespace allow_call_test
{
    inline void* volatile sink = nullptr;

    [[gnu::noinline]] void* allocate()
    {
        void* p = malloc (1024);
        sink = p;   // Stops this being a tail call to malloc
        return p;
    }

    [[gnu::noinline]] bool allowed_allocator()
    {
        return allocate() != nullptr;
    }

    [[gnu::noinline]] bool other_allocator()
    {
        return allocate() != nullptr;
    }
}
