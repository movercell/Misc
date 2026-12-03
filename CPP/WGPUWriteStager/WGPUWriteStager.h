// WGPUWriteStager by The Mover Cell.

// Requires a WGPUWRITESTAGER_IMPL file.

#pragma once

#include <webgpu/webgpu.h>
#include <vector>
#include <cstring>

// Used as a way to stage buffer writes.
class WGPUWriteStager {
    inline static constexpr size_t BufferSize = 1048576; // 1 MB
    inline static constexpr int AmountOfPremadeBuffers = 8; /// TODO

    struct WriteInfo {
        WGPUBuffer Dst;
        size_t OffsetFromSrc;
        size_t OffsetFromDst;
        size_t Amount;
    };
    struct Buffer {
        WGPUBuffer Memory;
        size_t CurrentPtr = 0;
        std::byte* Mapped;
        std::vector<WriteInfo> Writes;
    };
    std::vector<Buffer*> Free;
    std::vector<Buffer*> ToSubmit;
    std::vector<Buffer*> All;
    WGPUDevice device;

    Buffer* CreateBuffer();
    Buffer* GetBuffer(size_t Amount);

public:
    WGPUWriteStager() { ToSubmit.push_back(reinterpret_cast<Buffer*>(0xDEADBEEF)); }
    WGPUWriteStager(WGPUWriteStager&) = delete;
    ~WGPUWriteStager() {
        // Assumes device.poll(true, ...)
        for (auto buffer : All) {
            wgpuBufferDestroy(buffer->Memory);
            delete buffer;
        }
    }

    // Used to initialize the write stager.
    void Init(WGPUDevice Device);
    // Stages a write.
    std::byte* Stage(WGPUBuffer Dst, size_t Size, size_t Offset = 0);
    // Stages a write(Immediate);
    template<typename T>
    void Stage(WGPUBuffer Dst, T& Obj, size_t Offset = 0) {
        std::memcpy(Stage(Dst, sizeof(T), Offset), &Obj, sizeof(T));
    }
    // Submits all writes into a comamnd buffer.
    void Submit(WGPUCommandEncoder CommandEncoder);
    // Re-maps the submitted buffers, must be ran after the command buffer is submitted.
    void Remap();
};



#ifdef WGPUWRITESTAGER_IMPL

#include <stdexcept>
#include <cassert>
#define WGPUWRITESTAGER_ASSERT assert(ToSubmit.size() == 1 ? (*ToSubmit.rbegin()) != reinterpret_cast<Buffer*>(0xDEADBEEF) : true && "Attempted to use an uninitialized WGPUWriteStager!");

void WGPUWriteStager::Init(WGPUDevice Device) {
    device = Device;
    ToSubmit.clear(); // To remove the 0xDEADBEEF

    All.reserve(AmountOfPremadeBuffers);
    Free.reserve(AmountOfPremadeBuffers);
    ToSubmit.reserve(AmountOfPremadeBuffers);

    for (int i = 0; i < AmountOfPremadeBuffers; i++) {
        auto* buf = CreateBuffer();
        All.push_back(buf);
        Free.push_back(buf);
    }
}
WGPUWriteStager::Buffer* WGPUWriteStager::CreateBuffer() {
    WGPUBufferDescriptor desc;
    desc.usage = WGPUBufferUsage_CopySrc | WGPUBufferUsage_MapWrite;
    desc.size = BufferSize;
    desc.mappedAtCreation = true;
    desc.nextInChain = nullptr;
    desc.label = {"WGPUWriteStager staging buffer", WGPU_STRLEN};

    auto* buf = new Buffer;
    buf->Memory = wgpuDeviceCreateBuffer(device, &desc);
    buf->Mapped = std::start_lifetime_as_array<std::byte>(wgpuBufferGetMappedRange(buf->Memory, 0, BufferSize), BufferSize);
    return buf;
}
WGPUWriteStager::Buffer* WGPUWriteStager::GetBuffer(size_t Amount) {
    Buffer* Current;
    if (ToSubmit.size()) {
        Current = *ToSubmit.rbegin();

        if ((Current->CurrentPtr + Amount) <= BufferSize) return Current;
    }

    if (Free.size()) {
        Current = *Free.rbegin();
        Free.pop_back();
        ToSubmit.push_back(Current);
        return Current;
    }

    Current = CreateBuffer();
    All.emplace_back(Current);
    ToSubmit.emplace_back(Current);
    return Current;
}
std::byte* WGPUWriteStager::Stage(WGPUBuffer Dst, size_t Size, size_t Offset) {
    WGPUWRITESTAGER_ASSERT
    assert(!(Size % 4) && "Size must be a multiple of 4!");
    
    wgpuBufferAddRef(Dst);

    auto* buf = GetBuffer(Size);
    size_t ret = buf->CurrentPtr;
    buf->CurrentPtr += Size;
    WriteInfo write;
    write.Amount = Size;
    write.OffsetFromSrc = ret;
    write.Dst = Dst;
    write.OffsetFromDst = Offset;
    buf->Writes.push_back(std::move(write));

    return buf->Mapped + ret;
}
void WGPUWriteStager::Submit(WGPUCommandEncoder CommandEncoder) {
    WGPUWRITESTAGER_ASSERT
    for (auto buf : ToSubmit) {
        wgpuBufferUnmap(buf->Memory);

        for (auto& write : buf->Writes) {
            wgpuCommandEncoderCopyBufferToBuffer(CommandEncoder, buf->Memory, write.OffsetFromSrc, write.Dst, write.OffsetFromDst, write.Amount);
        }
    }
}
void WGPUWriteStager::Remap() {
    WGPUWRITESTAGER_ASSERT
    for (auto buf : ToSubmit) {
        WGPUBufferMapCallbackInfo callbackInfo;
        callbackInfo.callback = [](WGPUMapAsyncStatus status, WGPUStringView, void* user1, void* user2) {
            if (status != WGPUMapAsyncStatus_Success)
                throw new std::runtime_error("WGPUWriteStager: Failed to map buffer? How?");
            
            WGPUWriteStager* Stager = reinterpret_cast<WGPUWriteStager*>(user1);
            Buffer* Buf = reinterpret_cast<Buffer*>(user2);
            for (auto& write : Buf->Writes) {
                wgpuBufferRelease(write.Dst);
            }
            Buf->Writes.clear();
            Buf->CurrentPtr = 0;

            Buf->Mapped = std::start_lifetime_as_array<std::byte>(wgpuBufferGetMappedRange(Buf->Memory, 0, BufferSize), BufferSize);

            Stager->Free.push_back(Buf);
        };
        callbackInfo.userdata1 = reinterpret_cast<void*>(this);
        callbackInfo.userdata2 = reinterpret_cast<void*>(buf);
        callbackInfo.mode = WGPUCallbackMode_AllowProcessEvents;
        wgpuBufferMapAsync(buf->Memory, WGPUMapMode_Write, 0, BufferSize, callbackInfo);
    }
    ToSubmit.clear();
}

#endif