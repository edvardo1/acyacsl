#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

#define ACYACSL_IMPLEMENTATION
#include "acyacsl.h"

Allocator stdAllocator;

Void *zealloc(Usize size) {
	U8 *ptr = malloc(size);
	Usize i = 0;
	if (ptr == NULL) {
		printError(S("failed allocation"));
	}

	for (i = 0; i < size; i++) {
		ptr[i] = 0;
	}

	return ptr;
}

Void *dirtyAlloc(Usize size) {
	U8 *ptr = malloc(size);
	Usize i = 0;
	if (ptr == NULL) {
		printError(S("failed allocation"));
	}

	for (i = 0; i < size; i++) {
		ptr[i] = rand();
	}

	return ptr;
}


Void testDynamicArray(Void) {
	genDa(I32) arr = {0};
	I32 i = 0;

	for (i = 0; i < 20; i++) {
		daAppend(&arr, i * 3);
	}

	for (i = 0; (Usize)i < arr.len; i++) {
		assert(daAt(&arr, i) == i * 3);
	}

	daFree(&arr, stdAllocator);
}

/*
U32 intHash(Int *x) {
	return djb2(x, sizeof(*x));
}

Bool intEq(Int *a, Int *b) {
	return *a == *b;
}

DECLARE_HASHMAP(Map_Int_Int, map_Int_Int, Int, Int)
DEFINE_HASHMAP(Map_Int_Int, map_Int_Int, Int, Int, intHash, intEq, &stdAllocator)

Void testHashMap(Void) {
	Int key = 0, val = 0;
	Int err = 0;

	Map_Int_Int map = {0};
	Map_Int_Int_Iterator iterator = {0};

	err = map_Int_Int_atPutNoRef(&map, 0, 50); assert(!err);
	err = map_Int_Int_atPutNoRef(&map, 1, 60); assert(!err);
	err = map_Int_Int_atPutNoRef(&map, 2, 70); assert(!err);
	err = map_Int_Int_atPutNoRef(&map, 3, 80); assert(!err);
	err = map_Int_Int_atPutNoRef(&map, 4, 90); assert(!err);
	err = map_Int_Int_atDeleteNoRef(&map, 4); assert(!err);

	iterator = map_Int_Int_iterator(&map);
	while (map_Int_Int_next(&iterator, &key, &val)) {
		printf("[%d] = %d\n", key, val);
	}

	map_Int_Int_free(&map);
}
*/

U32 stringHash(String8 *string) {
	return string->len ^ djb2(string->buf, string->len);
}

Bool stringEquals(String8 *a, String8 *b) {
	return strEq(*a, *b);
}

#define HASHMAP_NAME             Map_String8_String8
#define HASHMAP_PREFIX           map_String8_String8
#define HASHMAP_KEY_TYPE         String8
#define HASHMAP_VALUE_TYPE       String8
#define HASHMAP_HASH_FUNCTION    stringHash
#define HASHMAP_KEY_EQUALS       stringEquals
#define HASHMAP_ALLOCATOR        (&stdAllocator)
/*#define HASHMAP_KEY_DESTRUCTOR   hashmap_standardKeyDestructor*/
/*#define HASHMAP_VALUE_DESTRUCTOR hashmap_standardValueDestructor*/
DECLARE_HASHMAP
DEFINE_HASHMAP
#undef HASHMAP_NAME
#undef HASHMAP_PREFIX
#undef HASHMAP_KEY_TYPE
#undef HASHMAP_VALUE_TYPE
#undef HASHMAP_HASH_FUNCTION
#undef HASHMAP_KEY_EQUALS
#undef HASHMAP_ALLOCATOR

/*
DECLARE_HASHMAP(Map_String8_String8, map_String8_String8, String8, String8)
DEFINE_HASHMAP(
	Map_String8_String8,
	map_String8_String8,
	String8, String8,
	stringHash, stringEquals,
	&stdAllocator
)
*/

Void testHashMap2(Void) {
	String8 key = {0}, otherVal = {0}, val = {0};
	Int err = 0;

	Map_String8_String8 map = {0};
	Map_String8_String8_Iterator iterator = {0};

	key = S("cool"); val = S("doll"); err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("drug"); val = S("fuck"); err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("blue"); val = S("zool"); err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("cool"); val = S("boom"); err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("foo");  val = S("bar");  err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("baz");  val = S("qux");  err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("duck"); val = S("suck"); err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("dog");  val = S("dug");  err = map_String8_String8_atPut(&map, &key, &val); assert(!err);
	key = S("dog");  val = S("cat");  err = map_String8_String8_atPut(&map, &key, &val); assert(!err);

	assert((map_String8_String8_atNoRef(&map, S("dog"), &val), strEq(val, S("cat"))));

	iterator = map_String8_String8_iterator(&map);
	while (map_String8_String8_next(&iterator, &key, &val)) {
		printf("[\"%.*s\"] = \"%.*s\"\n", Slens(key), Slens(val));
		map_String8_String8_atCopy(&map, &key, &otherVal);
		assert(strEq(val, otherVal));
	}

	err = map_String8_String8_atNoRef(&map, S("dog"),  &val); assert(!err && strEq(val, S("cat")));
	err = map_String8_String8_atNoRef(&map, S("duck"), &val); assert(!err && strEq(val, S("suck")));
	err = map_String8_String8_atNoRef(&map, S("baz"),  &val); assert(!err && strEq(val, S("qux")));
	err = map_String8_String8_atNoRef(&map, S("foo"),  &val); assert(!err && strEq(val, S("bar")));
	err = map_String8_String8_atNoRef(&map, S("cool"), &val); assert(!err && strEq(val, S("boom")));
	err = map_String8_String8_atNoRef(&map, S("blue"), &val); assert(!err && strEq(val, S("zool")));
	err = map_String8_String8_atNoRef(&map, S("drug"), &val); assert(!err && strEq(val, S("fuck")));

	map_String8_String8_free(&map);
}

Int main() {
	stdAllocator.alloc = dirtyAlloc;
	stdAllocator.free = free;
	testDynamicArray();
	/*testHashMap();*/
	testHashMap2();
	return 0;
}
