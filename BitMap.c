#include "BitMap.h"

void print_bitmap2(bitmap* bm) {
	if (bm == NULL) {
		return;
	}
	for (uint32_t i = 0; i < bm->n; i++) {
		for (uint32_t j = 0; j < bm->n; j++) {
			if (bitmap_test(bm, i, j)) {
				printf("1 ");
			}
			else {
				printf("0 ");
			}
		}
		printf("\n");
	}

	printf("==========================\n");
}

bitmap* bitmap_create(uint32_t n, malloc_ptr mall, free_ptr fr) {

	if (mall == NULL || fr == NULL || n == 0) {
		return NULL;
	}

	bitmap* bm = (bitmap*)mall(sizeof(bitmap));
	if (!bm) {
		return NULL;
	}


	bm->n = n;
	uint32_t size_in_bytes = ((n * n) / 8);
	if ((n * n) % 8) size_in_bytes++; // Round up to the nearest byte

	bm->bit_map_data = (uint8_t*)mall(sizeof(uint8_t) * size_in_bytes);
	if (!bm->bit_map_data) {
		fr(bm);
		return NULL;
	}


	for (uint32_t i = 0; i < size_in_bytes; i++) {
		bm->bit_map_data[i] = 0x00000000; // Initialize all bits to 0 0x00000000
	}
	bm->malloc_function = mall;
	bm->free_function = fr;
	bm->size_in_bytes = size_in_bytes;
	print_bitmap2(bm);
	return bm;
}
void translate_2D_to_1D(bitmap* bm, uint32_t i, uint32_t j, uint32_t* byte_index, uint32_t* bit_offset) {
	uint32_t bit_index = i * bm->n + j;
	*byte_index = bit_index / 8;
	*bit_offset = bit_index % 8;
}


void bitmap_set(bitmap* bm, uint32_t i, uint32_t j) {
	if (bm == NULL || i >= bm->n || j >= bm->n) {
		return;
	}

	uint32_t byte_index, bit_offset;
	translate_2D_to_1D(bm, i, j, &byte_index, &bit_offset);
	bm->bit_map_data[byte_index] |= (1 << (bit_offset) );

}

void bitmap_clear(bitmap* bm, uint32_t i, uint32_t j) {
	if (bm == NULL || i >= bm->n || j >= bm->n) {
		return;
	}
	uint32_t byte_index, bit_offset;
	translate_2D_to_1D(bm, i, j, &byte_index, &bit_offset);
	bm->bit_map_data[byte_index] &= ~(1 << bit_offset);

}

int bitmap_test(bitmap* bm, uint32_t i, uint32_t j) {
	if (bm == NULL || i >= bm->n || j >= bm->n) {
		return 0;
	}
	uint32_t byte_index, bit_offset;
	translate_2D_to_1D(bm, i, j, &byte_index, &bit_offset);
	return (bm->bit_map_data[byte_index] & (1 << bit_offset)) != 0;
}




void bitmap_destroy(bitmap* bm) {
	if (bm) {
		if (bm->bit_map_data) {
			bm->free_function(bm->bit_map_data);
		}
		bm->free_function(bm);
	}
}