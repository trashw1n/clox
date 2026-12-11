#include <stdio.h>
#include <string.h>

#include "memory.h"
#include "object.h"
#include "value.h"
#include "vm.h"

#define ALLOCATE_OBJ(type, objectType) \
    (type*)allocateObject(sizeof(type), objectType)


//returns a new Obj memory region pointer of the given size (for downcasting to memory region of given type)
static Obj* allocateObject(size_t sz, ObjType type){
    Obj* object = (Obj*)reallocate(NULL, 0, sz);
    object->type = type;
    object->nxt = vm.objects;
    vm.objects = object;
    return object;
}

//returns a new ObjString memory region pointer
static ObjString* allocateString(char* chars, int len, uint32_t hash){
    ObjString* string = ALLOCATE_OBJ(ObjString, OBJ_STRING);
    string->len = len;
    string->chars = chars;
    string->hash = hash;
    return string;
}

static uint32_t hashString(const char* key, int len){
    uint32_t hash = 2166136261u;
    for(int i = 0; i < len; i++){
        hash ^= (uint8_t)key[i];
        hash *= 16777619;
    }
    return hash;
}

//allocates a new raw string on heap and returns afer wrapping it in a ObjString memory region.
ObjString* copyString(const char* chars, int len){
    uint32_t hash = hashString(chars, len);
    char* heapChars = ALLOCATE(char, len + 1);
    memcpy(heapChars, chars, len);
    heapChars[len] = '\0';
    return allocateString(heapChars, len, hash);
}

//takes ownership of characters passed in and just wraps it in a ObjString memory region.
ObjString* takeString(char* chars, int len){
    uint32_t hash = hashString(chars, len);
    return allocateString(chars, len, hash);
}

void printObject(Value value){
    switch(OBJ_TYPE(value)){
        case OBJ_STRING: printf("%s", AS_CSTRING(value)); break;
    }
}