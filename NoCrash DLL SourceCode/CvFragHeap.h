#include <new>
#pragma once
#ifndef CV_FRAG_HEAP_H
#define CV_FRAG_HEAP_H

#include <windows.h>

//
// CvFragHeap
//   Private Low-Fragmentation Heap for CvGameCoreDLL's internal object allocations
//   (FFreeListTrashArray<T> nodes and T objects). Bypasses gDLL->newMem so we do
//   not pollute the EXE's process heap, which on long sessions fragments to
//   ~13 MB largest free block and triggers std::bad_alloc in the EXE.
//
//   Only use for allocations whose pointers never cross the DLL/EXE boundary.
//   Cross-boundary objects MUST keep using gDLL->newMem to stay free-compatible
//   with the EXE.
//
class CvFragHeap
{
public:
	// The rule above is about who frees the memory: the EXE may hold pointers to these
	// objects, but only FFreeListTrashArray creates and destroys them.
	template <class T> static T* create()
	{
		void* p = (heap() != NULL) ? HeapAlloc(heap(), 0, sizeof(T)) : NULL;
		if (p == NULL)
		{
			throw std::bad_alloc();
		}
#pragma push_macro("new")	// Debug builds define new as a macro, which breaks placement new
#undef new
		return new (p) T;
#pragma pop_macro("new")
	}

	template <class T> static void destroy(T* p)
	{
		p->~T();
		HeapFree(heap(), 0, p);
	}

private:
	static HANDLE heap()
	{
		static HANDLE hHeap = HeapCreate(0, 16 * 1024 * 1024, 0);	// growable; freed at process exit
		return hHeap;
	}
};

#endif // CV_FRAG_HEAP_H
