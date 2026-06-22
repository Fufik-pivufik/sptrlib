#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#ifndef MEMORY_EXCLUSIVE_PTR__H
#define MEMORY_EXCLUSIVE_PTR__H

struct exclusive_ptr {
  void* obj;

  int is_owner;
};

/* Exclusive pointer: pointer which owns object linked with it.
 * 1 pointer for 1 copy you can MOVE this pointer and change owner
 *
 *
 *
 *  Recomendation for use:
 *     DON'T use struct fields, 
 *    use only specific functions to get acces for fields!
 *    
 */
typedef struct exclusive_ptr eptr;



eptr make_exclusive_alloc(void* ptr, size_t size);  


eptr make_exclusive(const void* ptr, size_t size);  
void EPTR_FREE(eptr* ptr);
#define EPTR_GETVAL(TYPE, VAR) *((TYPE*)VAR.obj)
#define EPTR_GET(TYPE, VAR) (TYPE*)VAR.obj


/*
 *  Moves data from src 
 * returns new owner for object
 */
eptr EPTR_MOVE(eptr* src);


inline int eptr_isowner(const eptr* p) { return p->is_owner; }

/*  Drops ownership for this 
 * exclusive pointer. 
 *
 * If you'd use EPTR_FREE() for this pointer, it'll do nothing
 */
inline void eptr_drop(eptr* p) { p->is_owner = 0; }





#endif
