/*
 * #include "interface.h"
 #include "stdio.h"

 INTERFACE(Animal, void (*speak)(void *self); const char *(*name)(void *self););

 typedef struct {
	const char *name;
 } Cat;
 static const char *CatName(void *self) {
	Cat *c = self;
	return c->name;
 }
 static void CatSpeak(void *self) {
	printf("Meow\n");
	fflush(stdout);
 }
 IMPL(Animal, Cat, .name = CatName, .speak = CatSpeak);

 int main(void) {
	 Cat c = (Cat){.name="Charlie"};
	 Animal a = Cat_as_Animal(&c);
	 a.vt->speak(a.ptr);
	 printf("%s\n", a.vt->name(a.ptr));
 }

 */

#pragma once
#include "types.h"

#define INTERFACE(Name, ...)      \
	typedef struct Name##VTable { \
		__VA_ARGS__               \
	} Name##VTable;               \
	typedef struct Name {         \
		void* ptr;                \
		const Name##VTable* vt;   \
	} Name

#define IMPL(Iface, Type, ...)                                          \
	static const Iface##VTable Type##_##Iface##_vtable = {__VA_ARGS__}; \
	static inline Iface Type##_as_##Iface(Type* self) {                 \
		return (Iface){.ptr = self, .vt = &Type##_##Iface##_vtable};    \
	}

#define CALL(iface_var, method, ...) \
	(iface_var).vt->method((iface_var).ptr, ##__VA_ARGS__)

#define IFACE_VALID(iface_var) \
	((iface_var).ptr != NULL && (iface_var).vt != NULL)
