//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "std/memory.hpp"
#include "kernel.hpp"

using Kernel::Hardware::GetExtendedMemory;
using Kernel::Hardware::CopyMemory;
using Kernel::Hardware::FillMemory;
using Kernel::Hardware::CompareMemory;

struct alignas(8) MemoryBlock
{
    u32 size{};
    bool isFree{};

    MemoryBlock* next{};
    MemoryBlock* previous{};
};

static constexpr u32 HEAP_START = 0x00100000;
static constexpr u32 HEAP_ALIGNMENT = 8;

static MemoryBlock* firstBlock{};
static bool heapInitialized{};

//Align allocation size to the heap allocation
static u32 AlignSize(const u32 size)
{
    if (size > 0xFFFFFFFFu - (HEAP_ALIGNMENT - 1))
    {
        KPANIC(
            "ALLOCATION ERROR",
            "Allocation size caused an integer overflow!");
    }

    return (size + HEAP_ALIGNMENT - 1) & ~(HEAP_ALIGNMENT - 1);
}

//Initialize the heap using available extended RAM
static void InitializeHeap()
{
    if (heapInitialized) return;

    const u32 heapSize = GetExtendedMemory() & ~(HEAP_ALIGNMENT - 1);

    if (heapSize < sizeof(MemoryBlock) + HEAP_ALIGNMENT)
    {
        KPANIC(
            "ALLOCATION ERROR",
            "Insufficient extended memory to initialize heap!");
    }

    firstBlock = rcast<MemoryBlock*>(HEAP_START);

    firstBlock->size = heapSize - sizeof(MemoryBlock);
    firstBlock->isFree = true;
    firstBlock->next = nullptr;
    firstBlock->previous = nullptr;

    heapInitialized = true;
}

//Split a memory block if enough unused space remains
static void SplitBlock(
    MemoryBlock* block,
    const u32 size)
{
    //keep the entire block if the remaining space
    //cannot hold another usable memory block
    if (block->size - size < sizeof(MemoryBlock) + HEAP_ALIGNMENT) return;

    MemoryBlock* newBlock = rcast<MemoryBlock*>(rcast<u8*>(block + 1) + size);

    newBlock->size = block->size - size - sizeof(MemoryBlock);
    newBlock->isFree = true;
    newBlock->next = block->next;
    newBlock->previous = block;

    if (newBlock->next) newBlock->next->previous = newBlock;

    block->next = newBlock;
    block->size = size;
}

//Find the memory block associated with a payload address
static MemoryBlock* FindBlock(const void* data)
{
    MemoryBlock* block = firstBlock;

    while (block)
    {
        if (block + 1 == data) return block;
        block = block->next;
    }

    return nullptr;
}

//Merge a memory block with its next free block
static void MergeBlock(MemoryBlock* block)
{
    MemoryBlock* next = block->next;

    //cannot merge if there is no adjacent free block
    if (!next || !next->isFree) return;

    block->size += sizeof(MemoryBlock) + next->size;
    block->next = next->next;

    if (block->next) block->next->previous = block;
}

namespace Kernel::std
{
    /*
    static inline Result Resize(
        void** data,
        size_t byteCount)
    {
        if (data == NULL) return Result::EMPTY_ARGUMENT;
        if (byteCount == 0)
        {
            Free(*data);
            *data = NULL;
            return Result::SUCCESS;
        }

        void* resized = *data;
        Result res = Reallocate(&resized, byteCount);
        if (res != Result::SUCCESS) return res;

        *data = resized;
        return Result::SUCCESS;
    }
    */

    void Allocate(
        void** data,
        const u32 size)
    {
        if (!data
            || !size)
        {
            KPANIC(
                "ALLOCATION ERROR",
                "Allocation destination or size was invalid!");
        }

        InitializeHeap();

        const u32 alignedSize = AlignSize(size);

        MemoryBlock* block = firstBlock;

        //find the first available block large enough
        while (block)
        {
            if (block->isFree
                && block ->size >= alignedSize)
            {
                //split the block if enough unused space remains
                SplitBlock(block, alignedSize);

                block->isFree = false;

                //return the payload address after the block header
                *data = block + 1;

                return;
            }

            block = block->next;
        }

        KPANIC(
            "ALLOCATION ERROR",
            "Insufficient available heap memory!");
    }
    void Reallocate(
        void** data,
        const u32 newSize)
    {
        if (!data
            || !newSize)
        {
            KPANIC(
                "ALLOCATION ERROR",
                "Destination or size was invalid!");
        }

        //allocate new memory if no allocation exists
        if (!*data)
        {
            Allocate(data, newSize);
            return;
        }

        MemoryBlock* block = FindBlock(*data);

        if (!block
            || block->isFree)
        {
            KPANIC(
                "ALLOCATION ERROR",
                "Referenced an invalid memory block!");
        }

        const u32 alignedSize = AlignSize(newSize);

        //no resizing required
        if (alignedSize == block->size) return;

        //shrink the existing memory block
        if (alignedSize < block->size)
        {
            SplitBlock(block, alignedSize);

            //merge any adjacent free blocks
            if (block->next && block->next->isFree)
            {
                MergeBlock(block->next);
            }

            return;
        }

        //grow into the adjacent free block if large enough
        if (block->next
            && block->next->isFree
            && block->size + sizeof(MemoryBlock) 
                + block->next->size >= alignedSize)
        {
            MergeBlock(block);
            SplitBlock(block, alignedSize);

            return;
        }

        //allocate a larger memory block
        void* allocated{};
        Allocate(&allocated, newSize);

        //preserve existing data
        CopyMemory(
            rcast<u32>(*data),
            rcast<u32>(allocated),
            block->size);

        //release the old memory block
        Free(data);

        *data = allocated;
    }
    void Grow(
        void** data,
        u32* capacity,
        const u32 requiredBytes)
    {
        if (!data
            || !capacity)
        {
            KPANIC(
                "ALLOCATION ERROR",
                "Data or capacity was invalid!");
        }

        //existing capacity is sufficient
        if (requiredBytes <= *capacity) return;

        u32 newCapacity = *capacity == 0 ? 16 : *capacity;
        while (newCapacity < requiredBytes)
        {
            if (newCapacity > UINT32_MAX / 2)
            {
                newCapacity = requiredBytes;
                break;
            }
            newCapacity *= 2;
        }

        Reallocate(data, newCapacity);

        *capacity = newCapacity;
    }
    void Free(void** data)
    {
        if (!data
            || !*data)
        {
            KPANIC(
                "ALLOCATION ERROR",
                "Memory pointer was invalid!");
        }

        MemoryBlock* block = FindBlock(*data);

        if (!block
            || block->isFree)
        {
            KPANIC(
                "ALLOCATION ERROR",
                "Referenced an invalid memory block!");
        }

        block->isFree = true;

        //merge with the next free block
        MergeBlock(block);

        //merge with the previous free block
        if (block->previous
            && block->previous->isFree)
        {
            MergeBlock(block->previous);
        }

        //invalidate the caller's pointer
        *data = nullptr;
    }

    void Copy(
        void* dest,
        const void* source,
        const u32 size)
    {
        if (!dest
            || !source
            || !size)
        {
            KPANIC(
                "MEMORY ERROR",
                "Source, destination or size was invalid!");
        }

        CopyMemory(
            rcast<u32>(source),
            rcast<u32>(dest),
            size);
    }
    void Set(
        void* dest,
        const u8 value,
        const u32 size)
    {
        if (!dest
            || !size)
        {
            KPANIC(
                "MEMORY ERROR",
                "Destination or size was invalid!");
        }

        FillMemory(
            rcast<u32>(dest),
            value,
            size);
    }
    i32 Compare(
        const void* first,
        const void* second,
        const u32 size)
    {
        if (!first
            || !second
            || !size)
        {
            KPANIC(
                "MEMORY ERROR",
                "First, second or size was invalid!");
        }

        return CompareMemory(
            rcast<u32>(first),
            rcast<u32>(second),
            size);
    }
}