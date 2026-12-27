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
	static CvFragHeap& get();

	// The rule above is about who frees the memory: the EXE may hold pointers to these
	// objects (units, cities, ...), but only FFreeListTrashArray creates and destroys them.
	// Blocks never move, so those pointers stay valid. alloc() throws std::bad_alloc on failure.
	void* alloc(size_t bytes);
	void  free(void* p);

private:
	CvFragHeap();
	~CvFragHeap();
	CvFragHeap(const CvFragHeap&);
	CvFragHeap& operator=(const CvFragHeap&);

	HANDLE m_heap;
};

#endif // CV_FRAG_HEAP_H
