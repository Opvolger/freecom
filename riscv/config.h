/* config.h part for the RISC-V port: what this kernel does not have */

#undef FEATURE_KERNEL_SWAP_SHELL	/* there is plenty of memory */
#undef FEATURE_XMS_SWAP
#undef FEATURE_LONG_FILENAMES		/* needs INT 21h/71xxh */
#undef INCLUDE_CMD_LFNFOR
#undef FEATURE_INSTALLABLE_COMMANDS	/* needs INT 2Fh */
#undef INCLUDE_CMD_LOADHIGH		/* no upper memory */
#undef INCLUDE_CMD_LOADFIX
