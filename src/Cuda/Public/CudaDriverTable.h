#pragma once

#include <cuda.h>
#include <cudaTypedefs.h>

// Every driver entry point Corium calls, as (name, version). The version picks the variant cuGetProcAddress
// returns and must match the signature cuda.h maps the plain name to; see PFN_<name>_v<version> in cudaTypedefs.h.
// cuGetProcAddress itself is not listed: it is fetched from nvcuda.dll with GetProcAddress.
#define CORIUM_CUDA_DRIVER_CALLS(X)                    \
	/* Driver / init */                                \
	X(cuInit,                        2000)             \
	X(cuDriverGetVersion,            2020)             \
	X(cuGetErrorString,              6000)             \
	/* Device */                                       \
	X(cuDeviceGet,                   2000)             \
	X(cuDeviceGetCount,              2000)             \
	X(cuDeviceGetName,               2000)             \
	X(cuDeviceGetAttribute,          2000)             \
	X(cuDeviceGetUuid,               11040)            \
	X(cuDeviceTotalMem,              3020)             \
	X(cuDevicePrimaryCtxRetain,      7000)             \
	X(cuDevicePrimaryCtxRelease,     11000)            \
	/* Context */                                      \
	X(cuCtxCreate,                   12050)            \
	X(cuCtxDestroy,                  4000)             \
	X(cuCtxGetCurrent,               4000)             \
	X(cuCtxSetCurrent,               4000)             \
	X(cuCtxPushCurrent,              4000)             \
	X(cuCtxPopCurrent,               4000)             \
	X(cuCtxSynchronize,              2000)             \
	/* Device memory */                                \
	X(cuMemAlloc,                    3020)             \
	X(cuMemAllocPitch,               3020)             \
	X(cuMemFree,                     3020)             \
	X(cuMemGetInfo,                  3020)             \
	X(cuMemcpyDtoD,                  3020)             \
	X(cuMemcpyDtoDAsync,             3020)             \
	X(cuMemcpyDtoHAsync,             3020)             \
	X(cuMemcpyHtoDAsync,             3020)             \
	X(cuMemsetD8,                    3020)             \
	X(cuMemsetD16,                   3020)             \
	X(cuMemsetD32,                   3020)             \
	X(cuMemsetD8Async,               3020)             \
	X(cuMemsetD16Async,              3020)             \
	X(cuMemsetD32Async,              3020)             \
	/* Pinned / host memory */                         \
	X(cuMemAllocHost,                3020)             \
	X(cuMemHostAlloc,                2020)             \
	X(cuMemFreeHost,                 2000)             \
	X(cuMemHostRegister,             6050)             \
	X(cuMemHostUnregister,           4000)             \
	X(cuMemHostGetDevicePointer,     3020)             \
	/* Virtual memory */                               \
	X(cuMemAddressReserve,           10020)            \
	X(cuMemAddressFree,              10020)            \
	X(cuMemCreate,                   10020)            \
	X(cuMemRelease,                  10020)            \
	X(cuMemMap,                      10020)            \
	X(cuMemUnmap,                    10020)            \
	X(cuMemSetAccess,                10020)            \
	X(cuMemGetAllocationGranularity, 10020)            \
	X(cuMemExportToShareableHandle,  10020)            \
	/* Streams */                                      \
	X(cuStreamCreate,                2000)             \
	X(cuStreamCreateWithPriority,    5050)             \
	X(cuStreamDestroy,               4000)             \
	X(cuStreamQuery,                 2000)             \
	X(cuStreamSynchronize,           2000)             \
	X(cuStreamWaitEvent,             3020)             \
	X(cuStreamAddCallback,           5000)             \
	X(cuStreamBeginCapture,          10010)            \
	X(cuStreamEndCapture,            10000)            \
	/* Events */                                       \
	X(cuEventCreate,                 2000)             \
	X(cuEventDestroy,                4000)             \
	X(cuEventRecord,                 2000)             \
	X(cuEventQuery,                  2000)             \
	X(cuEventSynchronize,            2000)             \
	X(cuEventElapsedTime,            12080)            \
	X(cuIpcGetEventHandle,           4010)             \
	X(cuIpcOpenEventHandle,          4010)             \
	/* Graphs */                                       \
	X(cuGraphCreate,                 10000)            \
	X(cuGraphDestroy,                10000)            \
	X(cuGraphAddKernelNode,          12000)            \
	X(cuGraphAddMemcpyNode,          10000)            \
	X(cuGraphAddMemsetNode,          10000)            \
	X(cuGraphAddDependencies,        12030)            \
	X(cuGraphInstantiateWithFlags,   11040)            \
	X(cuGraphExecUpdate,             12000)            \
	X(cuGraphExecDestroy,            10000)            \
	X(cuGraphLaunch,                 10000)

namespace Corium::Cuda::Internal {
#define CORIUM_CUDA_DECLARE_PFN(name, ver) PFN_##name##_v##ver m_##name = nullptr;

	struct CudaDriverTable {
		CORIUM_CUDA_DRIVER_CALLS(CORIUM_CUDA_DECLARE_PFN)
	};

#undef CORIUM_CUDA_DECLARE_PFN
}
