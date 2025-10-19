#ifndef __BITMAP_H__
#define __BITMAP_H__

	#include <stdint.h>
	#include <stddef.h>

	typedef void* (*malloc_ptr)(size_t size);
	typedef void  (*free_ptr)(void* ptr);

	typedef struct {
		uint32_t n;
		uint8_t* bit_map_data;
		malloc_ptr malloc_function;
		free_ptr free_function;
		uint32_t size_in_bytes;

	}bitmap;

	#define create_bm(n) bitmap_create(n, malloc, free)

	bitmap* bitmap_create(uint32_t n , malloc_ptr mall , free_ptr fr);
	void bitmap_set(bitmap* bm, uint32_t i , uint32_t j);
	void bitmap_clear(bitmap* bm, uint32_t i , uint32_t j);
	int bitmap_test(bitmap* bm, uint32_t i, uint32_t j);
	void bitmap_destroy(bitmap* bm);



#endif 