#include<stdlib.h>
#include "memory.h"
#include "vm.h"

void* reallocate(void* pointer, size_t oldSize, size_t newSize){
    if(newSize == 0){
        free(pointer);
        return NULL;
    }
    void* result = realloc(pointer, newSize);
    if(result == NULL) exit(1);
    return result;
}

static void freeObject(Obj* object){
    switch(object->type){
        case OBJ_STRING: {
            ObjString* string = (ObjString*)object;
            //free the allocated string first, and then the wrapping object itself
            FREE_ARRAY(char, string->chars, string->len+1);
            FREE(ObjString, object);
            break;
        }

    }
}

void freeObjects(){
    Obj* object = vm.objects;
    while(object){
        Obj* nxt = object->nxt;
        freeObject(object);
        object = nxt;
    }
}