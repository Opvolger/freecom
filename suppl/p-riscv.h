/* Portable include file for 64-bit RISC-V (bare-metal FreeDOS port).

   Pointers are flat. A segment is a 32-bit paragraph number (address / 16), so
   "word" has 32 bits here; peekw() still reads 16 bits. The INT interface and
   dos.h come from the C library of the port. */

#ifndef P_RISCV_H
#define P_RISCV_H

#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <dos.h>
#include <errno.h>
#include <direct.h>
#ifndef EZERO
#define EZERO 0
#endif
#ifndef ENXIO
#define ENXIO ENODEV
#endif

#define cdecl
#define FAR far
#define __HAVE_FAR_IS_NEAR
#define _fmemcpy memcpy
#define _fmemmove memmove
#define _fmemset memset
#define _fmemchr memchr
#define _fmemcmp memcmp
#define _fstrlen strlen
#define _fstrcpy strcpy
#define _fstrchr strchr
#define _fstrcmp strcmp

#define G_ARGV _argv
#define G_ARGC _argc
#define G_ARG_DEF
#define G_ARG_INIT

typedef unsigned char byte;
typedef unsigned int word;
typedef unsigned FLAG;
typedef unsigned FLAG8;
typedef unsigned int dword;

#define peekb(segm,ofs) (*(byte *)MK_FP((segm),(ofs)))
#define peekw(segm,ofs) (*(unsigned short *)MK_FP((segm),(ofs)))
#define pokeb(segm,ofs,value) (peekb((segm),(ofs)) = (byte)(value))
#define pokew(segm,ofs,value) (peekw((segm),(ofs)) = (unsigned short)(value))
/* a segment stored in memory */
#define peekseg(segm,ofs) (*(unsigned int *)MK_FP((segm),(ofs)))
#define pokeseg(segm,ofs,value) (peekseg((segm),(ofs)) = (value))

/* fields of the PSP */
#define PSP_OFF_ENV offsetof(struct psp, env)
#define PSP_OFF_PARENT offsetof(struct psp, parent)
#define PSP_OFF_INT22 offsetof(struct psp, int22)

#define _osversion MK_OSVERS(_osmajor, _osminor)

typedef void *isr;
#define set_isrfct(num,fct) _dos_setvect((num), (isr)(fct))
#define get_isr(num,var) ((var) = _dos_getvect(num))
#define set_isr(num,var) _dos_setvect((num), (var))
#define ASMINTERRUPT

typedef struct {		/* the same layout as union REGPACK */
	unsigned int r_ax, r_bx, r_cx, r_dx, r_bp, r_si, r_di, r_ds, r_es, r_flags;
} IREGS;
#define intrpt(num,regs) intr((num), (union REGPACK *)(regs))

#endif
