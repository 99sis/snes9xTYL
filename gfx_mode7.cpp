#include "snes9x.h"

#include "memmap.h"
#include "ppu.h"
#include "cpuexec.h"
#include "display.h"
#include "gfx.h"
#include "apu.h"
#include "cheats.h"
#include "tile.h"

#define M7 19

#define RENDER_BACKGROUND_MODE7NEW_PHASE2(TYPE,FUNC,PITCH) \
    \
    uint8 *VRAM1 = VRAM + 1; \
    if (GPUPack.GFX.r2130 & 1) \
    { \
	if (IPPU.DirectColourMapsNeedRebuild) \
	    S9xBuildDirectColourMaps (); \
	GPUPack.GFX.ScreenColors = DirectColourMaps [0]; \
    } \
    else \
	GPUPack.GFX.ScreenColors = IPPU.ScreenColors; \
\
    int aa, cc; \
    int dir; \
    int startx, endx; \
    uint32 Left = 0; \
    uint32 Right = 256; \
    uint32 ClipCount = GPUPack.GFX.pCurrentClip->Count [bg]; \
\
    if (!ClipCount) \
	ClipCount = 1; \
\
    Screen += GPUPack.GFX.StartY*PITCH; \
/*    uint8 *Depth = GPUPack.GFX.DB + GPUPack.GFX.StartY * GPUPack.GFX.PPL;*/ \
    struct SLineMatrixData *l = &LineMatrixData [GPUPack.GFX.StartY]; \
\
    for (uint32 Line = GPUPack.GFX.StartY; Line <= GPUPack.GFX.EndY; Line++, Screen +=PITCH/*, Depth += GPUPack.GFX.PPL*/, l++) \
    { \
	int yy; \
\
	int32 HOffset = ((int32) LineData [Line].BG[0].HOffset << M7) >> M7; \
	int32 VOffset = ((int32) LineData [Line].BG[0].VOffset << M7) >> M7; \
\
	int32 CentreX = ((int32) l->CentreX << M7) >> M7; \
	int32 CentreY = ((int32) l->CentreY << M7) >> M7; \
\
	if (PPUPack.PPU.Mode7VFlip) \
	    yy = 261 - (int) Line; \
	else \
	    yy = Line; \
\
	if (PPUPack.PPU.Mode7Repeat == 0) \
	    yy += (VOffset - CentreY) % 1023; \
	else \
	    yy += VOffset - CentreY; \
	int BB = l->MatrixB * yy + (CentreX << 8); \
	int DD = l->MatrixD * yy + (CentreY << 8); \
\
	for (uint32 clip = 0; clip < ClipCount; clip++) \
	{ \
	    if (GPUPack.GFX.pCurrentClip->Count [bg]) \
	    { \
		Left = GPUPack.GFX.pCurrentClip->Left [clip][bg]; \
		Right = GPUPack.GFX.pCurrentClip->Right [clip][bg]; \
		if (Right <= Left) \
		    continue; \
	    } \
	    TYPE *p = (TYPE *) Screen + Left; \
	    if (PPUPack.PPU.Mode7HFlip) { \
		startx = Right - 1; \
		endx = Left - 1; \
		dir = -1; \
		aa = -l->MatrixA; \
		cc = -l->MatrixC; \
	    } \
	    else \
	    { \
		startx = Left; \
		endx = Right; \
		dir = 1; \
		aa = l->MatrixA; \
		cc = l->MatrixC; \
	    } \
	    int xx; \
	    if (PPUPack.PPU.Mode7Repeat == 0) \
		xx = startx + (HOffset - CentreX) % 1023; \
	    else \
		xx = startx + HOffset - CentreX; \
	    int AA = l->MatrixA * xx; \
	    int CC = l->MatrixC * xx; \
  		AA +=BB;\
  		CC +=DD;\
		int length = (endx-startx); \
		if (length<0) { length = -length; }\
\
		register uint32 Y;\
		register uint32 X;\
		register uint8* TileData;\
		register uint32 b;\
	  if (!PPUPack.PPU.Mode7Repeat) { \
			if (cc==0) {\
				register uint8* AdrY;\
				register int AdrY2;\
				Y = CC>>4; AdrY = &VRAM[((Y & 0x3f80) << 1)]; AdrY2 = (Y & 0x70);\
				while ((length>>3)!=0) {\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
				  	X = AA >> 7;\
			  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
					b = *(TileData + AdrY2 + (X & 14)); \
					*p++ = (FUNC); \
					AA+= aa;\
					\
					length -=8;\
				}\
				\
				while (length!=0) {\
				  	X = (AA >> 8);\
			  		TileData = VRAM1 + (AdrY[(X >> 2) & ~1] << 7); \
					b = *(TileData + AdrY2 + ((X & 7) << 1)); \
				  	*p++  = (FUNC);\
                    AA += aa;\
					length--;\
				}\
			} else {\
				while ((length>>3)!=0) {\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					length -= 8;\
				}\
				while (length!=0) {\
					X = AA >> 7;\
					Y = CC >> 4;\
					TileData = VRAM1 + (VRAM[((Y & 0x3f80) << 1) + ((X >> 3) & 0xfe)] << 7); \
					b = *(TileData + (Y & 0x70) + (X & 14)); \
					*p++ = (FUNC); \
					AA += aa; CC += cc;\
					length--;\
				}\
			}\
	  } else { \
	  	if (Settings.Dezaemon && PPUPack.PPU.Mode7Repeat == 2) {\
			for (int x = startx; x != endx; x += dir, AA += aa, CC += cc, p++) \
			{ \
			    int X = (AA >> 8) & 0x7ff; \
			    int Y = (CC >> 8) & 0x7ff; \
	\
			    if (((X | Y) & ~0x3ff) == 0) \
			    { \
					uint8 *TileData = VRAM1 + (VRAM[((Y & ~7) << 5) + ((X >> 2) & ~1)] << 7); \
					uint32 b = *(TileData + ((Y & 7) << 4) + ((X & 7) << 1)); \
				    *p = (FUNC); \
			    } \
			    else \
			    { \
					if (PPUPack.PPU.Mode7Repeat == 3) \
					{ \
					    X = (x + HOffset) & 7; \
					    Y = (yy + CentreY) & 7; \
					    uint32 b = *(VRAM1 + ((Y & 7) << 4) + ((X & 7) << 1)); \
						*p = (FUNC); \
					} \
			    } \
			} \
	    } else {\
			for (int x = startx; x != endx; x += dir, AA += aa, CC += cc, p++) \
			{ \
			    int X = (AA >> 8); \
			    int Y = (CC >> 8); \
	\
			    if (((X | Y) & ~0x3ff) == 0) \
			    { \
					uint8 *TileData = VRAM1 + (VRAM[((Y & ~7) << 5) + ((X >> 2) & ~1)] << 7); \
					uint32 b = *(TileData + ((Y & 7) << 4) + ((X & 7) << 1)); \
				    *p = (FUNC); \
			    } \
			    else \
			    { \
					if (PPUPack.PPU.Mode7Repeat == 3) \
					{ \
					    X = (x + HOffset) & 7; \
					    Y = (yy + CentreY) & 7; \
					    uint32 b = *(VRAM1 + ((Y & 7) << 4) + ((X & 7) << 1)); \
						*p = (FUNC); \
					} \
			    } \
			} \
	    }\
		} \
	} \
}


#define RENDER_BACKGROUND_MODE7NEW(TYPE,FUNC,PITCH) \
    \
    uint8 *VRAM1 = VRAM + 1; \
    if (GPUPack.GFX.r2130 & 1) \
    { \
	if (IPPU.DirectColourMapsNeedRebuild) \
	    S9xBuildDirectColourMaps (); \
	GPUPack.GFX.ScreenColors = DirectColourMaps [0]; \
    } \
    else \
	GPUPack.GFX.ScreenColors = IPPU.ScreenColors; \
\
    int aa, cc; \
    int dir; \
    int startx, endx; \
    uint32 Left = 0; \
    uint32 Right = 256; \
    uint32 ClipCount = GPUPack.GFX.pCurrentClip->Count [bg]; \
\
    if (!ClipCount) \
	ClipCount = 1; \
\
    Screen += GPUPack.GFX.StartY*PITCH; \
/*    uint8 *Depth = GPUPack.GFX.DB + GPUPack.GFX.StartY * GPUPack.GFX.PPL;*/ \
    struct SLineMatrixData *l = &LineMatrixData [GPUPack.GFX.StartY]; \
\
    for (uint32 Line = GPUPack.GFX.StartY; Line <= GPUPack.GFX.EndY; Line++, Screen +=PITCH/*, Depth += GPUPack.GFX.PPL*/, l++) \
    { \
	int yy; \
\
	int32 HOffset = ((int32) LineData [Line].BG[0].HOffset << M7) >> M7; \
	int32 VOffset = ((int32) LineData [Line].BG[0].VOffset << M7) >> M7; \
\
	int32 CentreX = ((int32) l->CentreX << M7) >> M7; \
	int32 CentreY = ((int32) l->CentreY << M7) >> M7; \
\
	if (PPUPack.PPU.Mode7VFlip) \
	    yy = 261 - (int) Line; \
	else \
	    yy = Line; \
\
	if (PPUPack.PPU.Mode7Repeat == 0) \
	    yy += (VOffset - CentreY) % 1023; \
	else \
	    yy += VOffset - CentreY; \
	int BB = l->MatrixB * yy + (CentreX << 8); \
	int DD = l->MatrixD * yy + (CentreY << 8); \
\
	for (uint32 clip = 0; clip < ClipCount; clip++) \
	{ \
	    if (GPUPack.GFX.pCurrentClip->Count [bg]) \
	    { \
		Left = GPUPack.GFX.pCurrentClip->Left [clip][bg]; \
		Right = GPUPack.GFX.pCurrentClip->Right [clip][bg]; \
		if (Right <= Left) \
		    continue; \
	    } \
	    TYPE *p = (TYPE *) Screen + Left; \
	    if (PPUPack.PPU.Mode7HFlip) { \
		startx = Right - 1; \
		endx = Left - 1; \
		dir = -1; \
		aa = -l->MatrixA; \
		cc = -l->MatrixC; \
	    } \
	    else \
	    { \
		startx = Left; \
		endx = Right; \
		dir = 1; \
		aa = l->MatrixA; \
		cc = l->MatrixC; \
	    } \
	    int xx; \
	    if (PPUPack.PPU.Mode7Repeat == 0) \
		xx = startx + (HOffset - CentreX) % 1023; \
	    else \
		xx = startx + HOffset - CentreX; \
	    int AA = l->MatrixA * xx; \
	    int CC = l->MatrixC * xx; \
			AA += BB;/* Change Laxer*/\
			CC += DD;/* Change Laxer*/\
			int length = (endx-startx); \
			if (length<0) { length = -length; }\
\
	  if (!PPUPack.PPU.Mode7Repeat) { \
			  	register int X = (AA >> 8) & 0x3ff; \
			  	register int Y = (CC >> 8) & 0x3ff; \
			  	uint8 *TileData; \
			  	uint32 b;\
			  	int32 nAA = AA + (length*aa); \
			  	int32 nCC = CC + (length*cc); \
\
				if (((nAA>>18) | (nCC>>18) | (AA >> 18) | (CC >> 18))==0) {\
TestNoClipping:\
					if (cc == 0) {\
						register uint8* AdrY;\
						register int AdrY2;\
						Y = (CC>>8) & 0x3ff; AdrY = &VRAM[((Y & ~7) << 5)]; AdrY2 = ((Y & 7) << 4);\
						\
						while ((length>>3)!=0) {\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	length -= 8;\
						}\
	\
						while (length!=0) {\
						  	X = (AA >> 8);\
					  		TileData = VRAM1 + (AdrY[(X >> 2) & ~1] << 7); \
							b = *(TileData + AdrY2 + ((X & 7) << 1)); \
						  	{ *p++  = (FUNC); }\
	                        AA += aa;\
							length--;\
						}\
					}\
					else\
					{\
						while ((length>>3)!=0) {\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc; \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc; \
	\
						  	length -= 8;\
						}\
	\
						while (length!=0) {\
						  	X = (AA >> 8); Y = (CC >> 8);\
						  	TileData = VRAM1 + (VRAM[((Y & ~1) << 5) + ((X >> 2) & ~1)] << 7);\
							b = *(TileData + ((Y & 7) << 4) + ((X & 7) << 1));\
						  	{ *p++  = (FUNC); }\
	                        AA += aa; CC += cc;\
							length--;\
						}\
					}\
				} else {/*Clipped*/\
					\
					register int X;\
					if (cc == 0) {\
						register uint8* AdrY;\
						register int AdrY2;\
					  	uint8 *TileData;\
					  	uint32 b;\
						Y = (CC>>8) & 0x3ff; AdrY = &VRAM[((Y & ~7) << 5)]; AdrY2 = ((Y & 7) << 4);\
						while ((length>>3)!=0) {\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
						  	X = (AA >> 7);\
					  		TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7); \
							b = *(TileData + AdrY2 + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa;\
	\
					        length -=8;\
						}\
						\
						\
						while (length!=0) {\
							X = (AA >> 7) & 0x7fe;\
							TileData = VRAM1 + (AdrY[(X >> 3) & 0xfe] << 7);\
							b = *(TileData + AdrY2 + (X & 0xe));\
							{ *p++ = (FUNC); }\
							AA += aa;\
							\
							length--;\
						}\
						\
					} else {/* Free Rotation */\
					  	uint8 *TileData; \
\
						while ((length>>3)!=0) {\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc; \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc;  \
	\
						  	X = (AA >> 7); Y = (CC >> 4); \
						  	TileData = VRAM1 + (VRAM[((Y & 0x3fe0) << 1) + ((X >> 3) & 0xfe)] << 7); \
							b = *(TileData + (Y & 0x70) + (X & 14)); \
						  	{ *p++  = (FUNC); } \
	                        AA += aa; CC += cc; \
	\
						  	length -= 8;\
						}\
	\
						while (length!=0) { \
						  	X = (AA >> 8) & 0x3ff; Y = (CC >> 8) & 0x3ff; \
						  	TileData = VRAM1 + (VRAM[((Y & ~7) << 5) + ((X >> 2) & ~1)] << 7); \
							b = *(TileData + ((Y & 7) << 4) + ((X & 7) << 1)); \
						  	{ *p++ = (FUNC); } \
	                        AA += aa; CC += cc;\
							length--;\
						}\
					} /* End Free Rotation */\
				} /*  End clipped Normal mode */ \
	  } else { \
	  	if (Settings.Dezaemon && PPUPack.PPU.Mode7Repeat == 2) {\
			for (int x = startx; x != endx; x += dir, AA += aa, CC += cc, p++) \
			{ \
			    int X = (AA >> 8) & 0x7ff; \
			    int Y = (CC >> 8) & 0x7ff; \
	\
			    if (((X | Y) & ~0x3ff) == 0) \
			    { \
					uint8 *TileData = VRAM1 + (VRAM[((Y & ~7) << 5) + ((X >> 2) & ~1)] << 7); \
					uint32 b = *(TileData + ((Y & 7) << 4) + ((X & 7) << 1)); \
				    *p = (FUNC); \
			    } \
			    else \
			    { \
					if (PPUPack.PPU.Mode7Repeat == 3) \
					{ \
					    X = (x + HOffset) & 7; \
					    Y = (yy + CentreY) & 7; \
					    uint32 b = *(VRAM1 + ((Y & 7) << 4) + ((X & 7) << 1)); \
						*p = (FUNC); \
					} \
			    } \
			} \
	    } else {\
			for (int x = startx; x != endx; x += dir, AA += aa, CC += cc, p++) \
			{ \
			    int X = (AA >> 8); \
			    int Y = (CC >> 8); \
	\
			    if (((X | Y) & ~0x3ff) == 0) \
			    { \
					uint8 *TileData = VRAM1 + (VRAM[((Y & ~7) << 5) + ((X >> 2) & ~1)] << 7); \
					uint32 b = *(TileData + ((Y & 7) << 4) + ((X & 7) << 1)); \
				    *p = (FUNC); \
			    } \
			    else \
			    { \
					if (PPUPack.PPU.Mode7Repeat == 3) \
					{ \
					    X = (x + HOffset) & 7; \
					    Y = (yy + CentreY) & 7; \
					    uint32 b = *(VRAM1 + ((Y & 7) << 4) + ((X & 7) << 1)); \
						*p = (FUNC); \
					} \
			    } \
			} \
	    }\
	  } \
	} \
}


void DrawBGMode7Background16New (uint16 *Screen, int bg)
{
    // /*GPUPack.GFX.ScreenColors [b & GPUPack.GFX.Mode7Mask]*/
    RENDER_BACKGROUND_MODE7NEW_PHASE2 (uint16, (GPUPack.GFX.ScreenColors [b]),256)
}

#define MODE7_PACKED_SIZE 0x4000

static uint8 __attribute__((aligned(64))) mode7_plane_map[MODE7_PACKED_SIZE];
static uint8 __attribute__((aligned(64))) mode7_plane_tiles[MODE7_PACKED_SIZE];

static void UpdateMode7PackedCache ()
{
    const uint32 *src = (const uint32*)VRAM;
    uint32 *map_dst = (uint32*)mode7_plane_map;
    uint32 *tile_dst = (uint32*)mode7_plane_tiles;

    for (uint32 i = 0; i < MODE7_PACKED_SIZE / 4; i++)
    {
        const uint32 w0 = src[i * 2];
        const uint32 w1 = src[i * 2 + 1];

        map_dst[i] =
            (w0 & 0x000000ffu) |
            ((w0 >> 8) & 0x0000ff00u) |
            ((w1 & 0x000000ffu) << 16) |
            ((w1 & 0x00ff0000u) << 8);

        tile_dst[i] =
            ((w0 >> 8) & 0x000000ffu) |
            ((w0 >> 16) & 0x0000ff00u) |
            ((w1 & 0x0000ff00u) << 8) |
            (w1 & 0xff000000u);
    }

    mode7_cache_dirty = 0;
}

static inline uint8 Mode7PackedPixelXY (uint32 x, uint32 y)
{
    const uint32 tile = mode7_plane_map[((y & ~7u) << 4) | (x >> 3)];
    return mode7_plane_tiles[(tile << 6) | ((y & 7u) << 3) | (x & 7u)];
}

static inline uint8 Mode7PackedPixel (int32 AA, int32 CC)
{
    return Mode7PackedPixelXY(((uint32)(AA >> 8)) & 0x3ffu,
                              ((uint32)(CC >> 8)) & 0x3ffu);
}

static inline int Mode7FloorDiv (int a, int b)
{
    int q = a / b;
    if ((a % b) < 0)
        q--;
    return q;
}

static inline int Mode7CeilDiv (int a, int b)
{
    return -Mode7FloorDiv(-a, b);
}

static inline void Mode7ClipRepeatRange (int value, int delta, int &lo, int &hi)
{
    const int maxValue = 0x3ffff;
    if (lo > hi)
        return;

    if (delta == 0)
    {
        if (value < 0 || value > maxValue)
        {
            lo = 1;
            hi = 0;
        }
        return;
    }

    int lower, upper;
    if (delta > 0)
    {
        lower = Mode7CeilDiv(-value, delta);
        upper = Mode7FloorDiv(maxValue - value, delta);
    }
    else
    {
        const int step = -delta;
        lower = Mode7CeilDiv(value - maxValue, step);
        upper = Mode7FloorDiv(value, step);
    }

    if (lower > lo)
        lo = lower;
    if (upper < hi)
        hi = upper;
}

static inline void Mode7FillRepeatBorder (uint8 *p, int startx, int startk, int dir,
                                          int count, int HOffset, int yy, int CentreY)
{
    if (count <= 0)
        return;

    const int ty = (yy + CentreY) & 7;
    const uint8 *tileRow = &mode7_plane_tiles[ty << 3];
    int x = startx + dir * startk;

    for (int i = 0; i < count; i++, x += dir)
        p[i] = tileRow[(x + HOffset) & 7];
}

void DrawBGMode7Background8New (uint8 *Screen, int bg)
{
    if (mode7_cache_dirty)
        UpdateMode7PackedCache();

    int aa, cc;
    int dir;
    int startx, endx;
    uint32 Left = 0;
    uint32 Right = 256;
    uint32 ClipCount = GPUPack.GFX.pCurrentClip->Count [bg];

    if (!ClipCount)
        ClipCount = 1;

    Screen += GPUPack.GFX.StartY * 256;
    struct SLineMatrixData *l = &LineMatrixData [GPUPack.GFX.StartY];

    for (uint32 Line = GPUPack.GFX.StartY; Line <= GPUPack.GFX.EndY; Line++, Screen += 256, l++)
    {
        int yy;

        const int32 HOffset = ((int32) LineData [Line].BG[0].HOffset << M7) >> M7;
        const int32 VOffset = ((int32) LineData [Line].BG[0].VOffset << M7) >> M7;
        const int32 CentreX = ((int32) l->CentreX << M7) >> M7;
        const int32 CentreY = ((int32) l->CentreY << M7) >> M7;

        if (PPUPack.PPU.Mode7VFlip)
            yy = 261 - (int) Line;
        else
            yy = Line;

        if (PPUPack.PPU.Mode7Repeat == 0)
            yy += (VOffset - CentreY) % 1023;
        else
            yy += VOffset - CentreY;

        const int BB = l->MatrixB * yy + (CentreX << 8);
        const int DD = l->MatrixD * yy + (CentreY << 8);

        for (uint32 clip = 0; clip < ClipCount; clip++)
        {
            if (GPUPack.GFX.pCurrentClip->Count [bg])
            {
                Left = GPUPack.GFX.pCurrentClip->Left [clip][bg];
                Right = GPUPack.GFX.pCurrentClip->Right [clip][bg];
                if (Right <= Left)
                    continue;
            }

            uint8 *p = Screen + Left;

            if (PPUPack.PPU.Mode7HFlip)
            {
                startx = Right - 1;
                endx = Left - 1;
                dir = -1;
                aa = -l->MatrixA;
                cc = -l->MatrixC;
            }
            else
            {
                startx = Left;
                endx = Right;
                dir = 1;
                aa = l->MatrixA;
                cc = l->MatrixC;
            }

            int xx;
            if (PPUPack.PPU.Mode7Repeat == 0)
                xx = startx + (HOffset - CentreX) % 1023;
            else
                xx = startx + HOffset - CentreX;

            int AA = l->MatrixA * xx;
            int CC = l->MatrixC * xx;
            AA += BB;
            CC += DD;

            int length = endx - startx;
            if (length < 0)
                length = -length;

            if (!PPUPack.PPU.Mode7Repeat)
            {
                while ((length >> 3) != 0)
                {
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    *p++ = Mode7PackedPixel(AA, CC); AA += aa; CC += cc;
                    length -= 8;
                }

                while (length != 0)
                {
                    *p++ = Mode7PackedPixel(AA, CC);
                    AA += aa;
                    CC += cc;
                    length--;
                }
            }
            else
            {
                if (Settings.Dezaemon && PPUPack.PPU.Mode7Repeat == 2)
                {
                    for (int x = startx; x != endx; x += dir, AA += aa, CC += cc, p++)
                    {
                        const int X = (AA >> 8) & 0x7ff;
                        const int Y = (CC >> 8) & 0x7ff;

                        if (((X | Y) & ~0x3ff) == 0)
                        {
                            *p = Mode7PackedPixelXY((uint32)X, (uint32)Y);
                        }
                        else if (PPUPack.PPU.Mode7Repeat == 3)
                        {
                            const int tx = (x + HOffset) & 7;
                            const int ty = (yy + CentreY) & 7;
                            *p = mode7_plane_tiles[(ty << 3) | tx];
                        }
                    }
                }
                else
                {
                    int insideStart = 0;
                    int insideEnd = length - 1;
                    Mode7ClipRepeatRange(AA, aa, insideStart, insideEnd);
                    Mode7ClipRepeatRange(CC, cc, insideStart, insideEnd);

                    if (insideStart > insideEnd)
                    {
                        if (PPUPack.PPU.Mode7Repeat == 3)
                            Mode7FillRepeatBorder(p, startx, 0, dir, length,
                                                  HOffset, yy, CentreY);
                    }
                    else
                    {
                        if (PPUPack.PPU.Mode7Repeat == 3 && insideStart > 0)
                            Mode7FillRepeatBorder(p, startx, 0, dir, insideStart,
                                                  HOffset, yy, CentreY);

                        int AAin = AA + aa * insideStart;
                        int CCin = CC + cc * insideStart;
                        int insideLength = insideEnd - insideStart + 1;
                        uint8 *pin = p + insideStart;

                        while ((insideLength >> 3) != 0)
                        {
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8)); AAin += aa; CCin += cc;
                            insideLength -= 8;
                        }

                        while (insideLength != 0)
                        {
                            *pin++ = Mode7PackedPixelXY((uint32)(AAin >> 8), (uint32)(CCin >> 8));
                            AAin += aa;
                            CCin += cc;
                            insideLength--;
                        }

                        if (PPUPack.PPU.Mode7Repeat == 3 && insideEnd + 1 < length)
                            Mode7FillRepeatBorder(p, startx, insideEnd + 1, dir,
                                                  length - insideEnd - 1,
                                                  HOffset, yy, CentreY);
                    }
                }
            }
        }
    }
}

void DrawBGMode7Background16PrioNew (uint16 *Screen, int bg, uint32 prio)
{
	if ((GPUPack.GFX.Mode7PriorityMask >> 7)!=prio) { return; } else {
    	DrawBGMode7Background16New (Screen, bg);
 	}
}