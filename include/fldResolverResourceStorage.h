#ifndef FLDRESOLVERRESOURCESTORAGE_H
#define FLDRESOLVERRESOURCESTORAGE_H

#include "sdf_resource.h"

extern char *fldResolverFL1Data[4];
extern sdfMemHandle_t *fldD3pHandle[4];
/* The loader writes EE address words through a u32 output parameter. */
extern u32 fldD3pData[4];

#endif
