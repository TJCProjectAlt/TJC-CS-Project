#include "pch.h"
#include "mem.h"

namespace mem
{
	void Patch(BYTE* dst, BYTE* src, unsigned int size)
	{
		DWORD oldprotect;
		VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldprotect);
		memcpy(dst, src, size);
		VirtualProtect(dst, size, oldprotect, &oldprotect);
	}

	void Nop(BYTE* dst, unsigned int size)
	{
		DWORD oldprotect;
		VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldprotect);
		memset(dst, 0x90, size);
		VirtualProtect(dst, size, oldprotect, &oldprotect);
	}

	uintptr_t FindDMAAddy(uintptr_t ptr, std::vector<unsigned int> offsets)
	{
		uintptr_t addr = ptr;
		for (unsigned int i = 0; i < offsets.size(); i++)
		{
			addr = *(uintptr_t*)addr;
			addr += offsets[i];
		}
		return addr;
	}

	bool Detour32(BYTE* src, BYTE* dst, const uintptr_t len)
	{
		if (len < 5)
			return false;

		DWORD curProtection;
		VirtualProtect(src, len, PAGE_EXECUTE_READWRITE, &curProtection);

		uintptr_t relativeAddress = dst - src - 5;

		*src = 0xE9;

		*(uintptr_t*)(src + 1) = relativeAddress;

		VirtualProtect(src, len, curProtection, &curProtection);
	}

	BYTE* TrampHook32(BYTE* src, BYTE* dst, const uintptr_t len)
	{
		if (len < 5)
			return 0;

		// Create Gateway
		BYTE* gateway = (BYTE*)VirtualAlloc(0, len, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

		// Write stole bytes to gateway
		memcpy_s(gateway, len, src, len);

		// Get gateway to destination address
		uintptr_t gatewayRelativeAddr = src - gateway - 5;

		// add the jmp opcode to the end of the gateway
		*(gateway + len) = 0xE9;

		// Write the addr of the gateway to the jmp
		*(uintptr_t*)((uintptr_t)gateway + len + 1) = gatewayRelativeAddr;

		// Perform the detour

		Detour32(src, dst, len);

		return gateway; 
	}
}