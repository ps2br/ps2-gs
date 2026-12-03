//  ____     ___ |    / _____ _____
// |  __    |    |___/    |     |
// |___| ___|    |    \ __|__   |     gsKit Open Source Project.
// ----------------------------------------------------------------------
// Copyright 2017 - Rick "Maximus32" Gaiser <rgaiser@gmail.com>
// Copyright 2004 - Chris "Neovanglist" Gilbert <Neovanglist@LainOS.org>
// Licenced under Academic Free License version 2.0
// Review gsKit README & LICENSE files for further details.
//
// gsHires.h - Header for gsHires.c
//

#ifndef __GSTEXMANAGER_H__
#define __GSTEXMANAGER_H__


#include "gsKit.h"


#ifdef __cplusplus
extern "C" {
#endif


enum ETransferMode {
	ETM_INLINE = 0,
	ETM_DIRECT
};


/// Initialize the texture manager
void gsKit_TexManager_init(GSGLOBAL * gsGlobal);

/// Set the texture transfer mode (inline or direct)
void gsKit_TexManager_setmode(GSGLOBAL * gsGlobal, enum ETransferMode mode);

/// Bind a texture to VRAM, will automatically transfer the texture.
unsigned int gsKit_TexManager_bind(GSGLOBAL * gsGlobal, GSTEXTURE * tex);

/// Invalidate a texture, will automatically transfer the texture on next bind call.
void gsKit_TexManager_invalidate(GSGLOBAL * gsGlobal, GSTEXTURE * tex);

/// Free the texture, this is mainly a performance optimization.
/// The texture will be automatically freed if not used.
void gsKit_TexManager_free(GSGLOBAL * gsGlobal, GSTEXTURE * tex);

/// When starting a next frame (on vsync/swap), call this function.
/// It updates texture usage statistics.
void gsKit_TexManager_nextFrame(GSGLOBAL * gsGlobal);

/// gsKit_TexManager_reserve and gsKit_TexManager_release are available
#define GSKIT_TEXMANAGER_RESERVE 1

/// Reserve VRAM managed by the texture manager for something else than a
/// texture bound with gsKit_TexManager_bind, e.g. a render target.
/// align (a power of 2, in bytes) is the alignment of the returned address,
/// GS_VRAM_BLOCKSIZE_8K for a frame or Z buffer. Textures in the way are
/// evicted (and transferred again on their next bind), the reserved block is
/// never evicted. Returns the VRAM address, or GSKIT_ALLOC_ERROR.
/// gsKit_TexManager_init releases every reservation.
unsigned int gsKit_TexManager_reserve(GSGLOBAL * gsGlobal, unsigned int size, unsigned int align);

/// Release VRAM reserved with gsKit_TexManager_reserve
void gsKit_TexManager_release(GSGLOBAL * gsGlobal, unsigned int vram);


#ifdef __cplusplus
};
#endif


#endif /* __GSTEXMANAGER_H__ */
