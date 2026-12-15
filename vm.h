#ifndef clox_vm_h
#define clox_vm_h

#define STACK_MAX 256

#include "chunk.h"
#include "value.h"
#include "table.h"

typedef struct {
    Chunk* chunk;
    uint8_t* ip;
    Value stack[STACK_MAX];
    Table strings;
    Value* stackTop;
    
    Obj* objects;
} VirtualMachine;

typedef enum {
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR
} InterpretResult;

extern VirtualMachine vm;

void initVM();
void freeVM();
InterpretResult interpret(const char* src);
void push(Value value);
Value pop();

#endif