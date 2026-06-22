#include "memory/ex_ptr.h"


eptr make_exclusive_alloc(void* ptr, size_t size) {
  eptr result;
  result.is_owner = 1;
  result.obj = malloc(size);
  memcpy(result.obj, ptr, size);

  free(ptr);

  return result;
}

eptr make_exclusive(const void* ptr, size_t size) {
  eptr result;
  result.is_owner = 1;
  result.obj = malloc(size);
  memcpy(result.obj, ptr, size);

  return result;
}

void EPTR_FREE(eptr *ptr) {
  if (ptr->is_owner && ptr->obj != NULL) {
    free(ptr->obj);
    ptr->is_owner = 0;
  }
}


eptr EPTR_MOVE(eptr *src) {
  eptr result;
  result.is_owner = 1;
  src->is_owner = 0;

  result.obj = src->obj;
  src->obj = NULL;
  return result;
}
