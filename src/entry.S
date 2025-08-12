/*!
 * Set's up a normal kernel
 * Kernel memory will range from 0xC0000000 to 0xFFFFFFFF.
 * This means that the kernel will have 1 GiB of memory,
 * and user-mode programs will have 3 GiB of memory.
 *
 * No idea how tho.
 *
 * Here is the idea that I have:
 *   -> There will be one pml4t. That is 0-256 TiB
 *   -> The first entry will point to one pdpt.
 *   -> There will only be one pdpt. That is 0-512 GiB
 *   -> The first entry will point to a pdt.
 *   -> Every entry will point to a page table. Each contributes 2 MiB
 *      of memory.
 *   -> Each page table will contain a bunch of pointers to page frames.
 *   -> Each page frame will be 4 KiB
 */

        .data

        .extern _bss
        .extern _ebss

        .global gdt64
        .type gdt64, @object
gdt64:
        .quad 0x0000000000000000
        .quad 0x0000000000000000

__KERNEL_CS = . - gdt64
gdt64.kernel_code:
        .quad 0x00AF9A000000FFFF
        .quad 0x0000000000000000

__KERNEL_DS = . - gdt64
gdt64.kernel_data:
        .quad 0x00CF92000000FFFF
        .quad 0x0000000000000000
        
        .size gdt64, . - gdt64

        .type gdt64_selector, @object
gdt64_selector:
        .short . - gdt64 - 1
        .quad 0 /* Placeholder */
        .size gdt64_selector, . - gdt64_selector

        .type gdt32, @object
gdt32:
        .quad 0x0000000000000000

__BOOT_CS = . - gdt32
gdt32.code:
        .quad 0x00CF9A000000FFFF

__BOOT_DS = . - gdt32
gdt32.data:
        .quad 0x00CF92000000FFFF

        .size gdt32, . - gdt32

        .type gdt32_selector, @object
gdt32_selector:
        .short . - gdt32 - 1
        .long 0 /* Placeholder */
        .size gdt32_selector, . - gdt32_selector

/* ------------------------------ */

        .bss

boot_stack_bottom:
        .fill 16384, 1, 0
boot_stack_top:

/* ------------------------------ */

        .section ".page_tables", "w", @nobits

        .global boot_pml4t
        .type boot_pml4t, @object
boot_pml4t:
        .align 4096
        .fill 4096, 1, 0
        .size boot_pml4t, . - boot_pml4t

        .global boot_pdpt
        .type boot_pdpt, @object
boot_pdpt:
        .align 4096
        .fill 4096, 1, 0
        .size boot_pdpt, . - boot_pdpt

        .global boot_pdt
        .type boot_pdt, @object
boot_pdt:
        .align 4096
        .fill 4096, 1, 0
        .size boot_pdt, . - boot_pdt

        .global boot_pts
        .type boot_pts, @object
boot_pts:
        .align 4096
        .fill 4096 * 512, 1, 0
        .size boot_pts, . - boot_pts

/* ------------------------------ */

        .text
        .code32

        .extern kmain

#define REL_ADDR(a) ((a) - _start)

        .global _start
        .type _start, @function
_start:
        cli
        cld
        
        /* Disable paging in case it's on */
        movl    %cr0, %edx
        andl    $(~(1 << 31)), %edx
        movl    %edx, %cr0

        /* Use the starting 4 bytes of the multiboot info structure as a scratch space */
        movl    %ebx, %esp
        movl    (%ebx), %edi /* Save those bytes */

        /* Neat little trick to get the actual physical address of _start and store it in ebp */
        call    1f
1:
        popl    %ebp
        subl    $REL_ADDR(1b), %ebp
        
        movl    %edi, (%ebx) /* Restore those bytes */

        leal    REL_ADDR(boot_stack_top)(%ebp), %esp

        /* As per the multiboot2 spec, eax and ebx will be loaded
         * with important stuff by the bootloader.
         */
        pushl   %eax
        pushl   %ebx

        leal    REL_ADDR(gdt32)(%ebp), %ebx
        movl    %ebx, REL_ADDR(gdt32_selector + 2)(%ebp)
        lgdt    REL_ADDR(gdt32_selector)(%ebp)

        leal    REL_ADDR(1f)(%ebp), %ebx
        pushl   $__BOOT_CS
        pushl   %ebx
        lretl
1:
        movl    $__BOOT_DS, %eax
        movl    %eax, %ds
        movl    %eax, %ss
        movl    %eax, %es
        movl    %eax, %fs
        movl    %eax, %gs

        /* Save original eflags value. */
        pushfl

        /* Flip ID bit of eflags. */
        pushfl
        xorl    $(1 << 21), (%esp)
        popfl

        /* Put new eflags value into eax. */
        pushfl
        popl    %eax

        /* Xor original into eax. */
        xorl    (%esp), %eax

        /* Restore original eflags value. */
        popf

        /* See if the ID bit is one. if not, panic. */
        testl   $(1 << 21), %eax
        jz      halt

        /* Check for physical address extension support. */
        movl    $1, %eax
        cpuid
        testl   $(1 << 6), %edx
        jz      halt

        /* Check for long mode support. */
        movl    $0x80000001, %eax
        cpuid
        test    $(1 << 29), %edx
        jz      halt

        /* Set up boot_pml4t[0] */
        leal    REL_ADDR(boot_pdpt)(%ebp), %ebx
        orl     $0x3, %ebx
        movl    %ebx, REL_ADDR(boot_pml4t)(%ebp)

        /* Set up boot_pdpt[0] */
        leal    REL_ADDR(boot_pdt)(%ebp), %ebx
        orl     $0x3, %ebx
        movl    %ebx, REL_ADDR(boot_pdpt)(%ebp)

        /* Set up boot_pdt */
        movl    $512, %ecx
        leal    REL_ADDR(boot_pdt)(%ebp), %edi
        leal    REL_ADDR(boot_pts)(%ebp), %ebx
        orl     $0x3, %ebx
1:
        movl    %ebx, (%edi)
        addl    $8, %edi
        addl    $4096, %ebx
        loop    1b

        /* Identity map the 1 GiB of memory */
        
        /* Calculate the number of pages to use */
        mov     $0x40000, %ecx
        leal    REL_ADDR(boot_pts)(%ebp), %edi
        xor     %ebx, %ebx
        orl     $0x3, %ebx
1:
        movl    %ebx, (%edi)
        addl    $8, %edi
        addl    $4096, %ebx
        loop    1b

        /* Enable PAE */
        movl    %cr4, %eax
        orl     $(1 << 5), %eax
        movl    %eax, %cr4

        /* Load CR3 with the physical address of boot_pml4t. */
        leal    REL_ADDR(boot_pml4t)(%ebp), %eax
        movl    %eax, %cr3

        /* Set the long mode bit in the IA32_EFER MSR. */
        movl    $0xC0000080, %ecx
        rdmsr
        orl     $(1 << 8), %eax
        wrmsr

        /* Enable paging */
        movl    %cr0, %eax
        orl     $((1 << 31) | (1 << 0)), %eax
        movl    %eax, %cr0

        hlt

        popl    %ebx
        popl    %eax

        /* Load the 64 bit GDT and reload the CS register */
        leal    REL_ADDR(gdt64)(%ebp), %edx
        movl    %edx, REL_ADDR(gdt64_selector + 2)(%ebp)
        lgdt    REL_ADDR(gdt64_selector)(%ebp)
        
        pushl   $__KERNEL_CS
        leal    REL_ADDR(1f)(%ebp), %edx
        pushl   %edx
        lretl

        .code64
1:
        movl    %esp, %esp
        movl    %ebp, %ebp /* This might look reduntant, but it zero extends the register. */
        movl    %eax, %eax
        movl    %ebx, %ebx

        movl    $__KERNEL_DS, %edx
        movl    %edx, %ds
        movl    %edx, %fs
        movl    %edx, %gs
        movl    %edx, %es
        movl    %edx, %ss
        
        movq    %rsp, %rbp

#if 0
        movq    $_ebss, %rcx
        subq    $_bss, %rcx
        shrq    $8, %rcx
        movq    _bss(%rip), %rdi
        xorq    %rax, %rax
        rep stosq
#endif


        movq    %rax, %rdi
        movq    %rbx, %rsi
        jmp    kmain

        /* Just in case kmain returns for whatever reason--It shouldn't btw.
         * If it does return, something very wrong has happened.
         */
halt:
        cli
1:
        hlt
        jmp     1b
        .size _start, . - _start

