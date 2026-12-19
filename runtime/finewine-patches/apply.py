#!/usr/bin/env python3
"""Applies Silver Palace macOS 15 + ACE + D3DMetal patches to FineWine."""
import argparse
import os
import re
import sys

MACOS_TARGET_SCRIPTS = [
    "scripts/build-dxmt.sh",
    "scripts/build-finewine-deps.sh",
    "scripts/build-finewine-runtime.sh",
    "scripts/build-finewine.sh",
    "scripts/build-mtld3d.sh",
    "scripts/build-steam-bridge.sh",
    "scripts/lib/build-notification-helper.sh",
    "scripts/lib/build-presence-helper.sh",
    "scripts/lib/check-runtime-compat.sh",
]


def replace_once(text: str, target: str, replacement: str, label: str) -> str:
    if target not in text:
        raise RuntimeError(f"target not found for {label}")
    if text.count(target) != 1:
        raise RuntimeError(f"target matched {text.count(target)} times for {label}")
    return text.replace(target, replacement, 1)


def edit_file(path: str, transform) -> bool:
    with open(path, "r", encoding="utf-8") as f:
        before = f.read()
    after = transform(before)
    if after == before:
        return False
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write(after)
    return True


def patch_finewine_repo(repo_dir: str) -> None:
    for rel in MACOS_TARGET_SCRIPTS:
        p = os.path.join(repo_dir, rel)
        if not os.path.isfile(p):
            continue

        def _lower_target(s: str) -> str:
            s = re.sub(r'^(export\s+)?MACOSX_DEPLOYMENT_TARGET="26\.0"', r'\1MACOSX_DEPLOYMENT_TARGET="15.0"', s, flags=re.M)
            s = re.sub(r'^MACOS_MIN="26\.0"', 'MACOS_MIN="15.0"', s, flags=re.M)
            s = s.replace("MACOSX_DEPLOYMENT_TARGET=26.0", "MACOSX_DEPLOYMENT_TARGET=15.0")
            s = s.replace('MIN="${2:-26.0}"', 'MIN="${2:-15.0}"')
            s = s.replace('OLDEST="${2:-26.0}"', 'OLDEST="${2:-15.0}"')
            s = s.replace('" "$REPO/build/finewine-runtime" 26.0', '" "$REPO/build/finewine-runtime" 15.0')
            return s

        changed = edit_file(p, _lower_target)
        print(f"  {rel}: {'updated' if changed else 'ok'}")

    gated = os.path.join(repo_dir, "scripts/lib/macos-gated-apis.txt")
    if os.path.isfile(gated):
        def _add_dispatch_once(s: str) -> str:
            if "_dispatch_once_f" in s:
                return s
            if not s.endswith("\n"):
                s += "\n"
            return s + "_dispatch_once_f                        -      present since macOS 10.6; marked weak in Xcode SDK headers for dispatch_once inline fastpath\n"

        changed = edit_file(gated, _add_dispatch_once)
        print(f"  scripts/lib/macos-gated-apis.txt: {'updated' if changed else 'ok'}")


def patch_ntdll_misc_h(s: str) -> str:
    if "arm64ec_acquire_host_page" in s:
        return s
    target = "extern void invoke_arm64ec_syscall(void);"
    replacement = (
        "extern void invoke_arm64ec_syscall(void);\n"
        "extern void arm64ec_notify_exec_page( void *addr, SIZE_T size, ULONG protect );\n"
        "extern int arm64ec_acquire_host_page( ULONG_PTR host_page );\n"
        "extern void arm64ec_release_host_page( ULONG_PTR host_page );\n"
        "extern BOOL arm64ec_is_host_page_active( ULONG_PTR host_page, DWORD *owner_tid );"
    )
    return replace_once(s, target, replacement, "ntdll_misc.h declarations")


def patch_signal_arm64ec_c(s: str) -> str:
    if "Notify the x64 emulator of non-image section views" not in s:
        target_map = (
            "        NtUnmapViewOfSection( GetCurrentProcess(), addr );\n"
            "        *ret_status = status;\n"
            "        return;\n"
            "    }\n"
            "}"
        )
        repl_map = (
            "        NtUnmapViewOfSection( GetCurrentProcess(), addr );\n"
            "        *ret_status = status;\n"
            "        return;\n"
            "    }\n"
            "\n"
            "    /* Notify the x64 emulator of non-image section views (e.g. SEC_NO_CHANGE executable remaps). */\n"
            "    if (pNotifyMemoryAlloc && !(alloc & MEM_RESERVE))\n"
            "    {\n"
            "        pNotifyMemoryAlloc( addr, size, MEM_COMMIT, protect, FALSE, 0 );\n"
            "        pNotifyMemoryAlloc( addr, size, MEM_COMMIT, protect, TRUE, STATUS_SUCCESS );\n"
            "    }\n"
            "}"
        )
        s = replace_once(s, target_map, repl_map, "signal_arm64ec.c notify_map_view_of_section")

    if "arm64ec_acquire_host_page" not in s:
        target_prot = (
            "NTSTATUS SYSCALL_API NtProtectVirtualMemory( HANDLE process, PVOID *addr_ptr, SIZE_T *size_ptr,\n"
            "                                             ULONG new_prot, ULONG *old_prot )\n"
            "{\n"
            "    BOOL is_current = RtlIsCurrentProcess( process );\n"
            "    NTSTATUS status;\n"
            "\n"
            "    if (!enter_syscall_callback())\n"
            "        return syscall_NtProtectVirtualMemory( process, addr_ptr, size_ptr, new_prot, old_prot );\n"
            "\n"
            "    if (!is_current) send_cross_process_notification( process, CrossProcessPreVirtualProtect,\n"
            "                                                      *addr_ptr, *size_ptr, 2, new_prot, 0 );\n"
            "    else if (pNotifyMemoryProtect) pNotifyMemoryProtect( *addr_ptr, *size_ptr, new_prot, FALSE, 0 );\n"
            "\n"
            "    status = syscall_NtProtectVirtualMemory( process, addr_ptr, size_ptr, new_prot, old_prot );\n"
            "\n"
            "    if (!is_current) send_cross_process_notification( process, CrossProcessPostVirtualProtect,\n"
            "                                                      *addr_ptr, *size_ptr, 2, new_prot, status );\n"
            "    else if (pNotifyMemoryProtect) pNotifyMemoryProtect( *addr_ptr, *size_ptr, new_prot, TRUE, status );\n"
            "\n"
            "    leave_syscall_callback();\n"
            "    return status;\n"
            "}"
        )
        repl_prot = (
            "static RTL_SRWLOCK active_hp_lock = RTL_SRWLOCK_INIT;\n"
            "static struct {\n"
            "    ULONG_PTR host_page;\n"
            "    DWORD tid;\n"
            "} active_host_pages[256];\n"
            "\n"
            "int arm64ec_acquire_host_page( ULONG_PTR host_page )\n"
            "{\n"
            "    DWORD tid = (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread;\n"
            "    int i, free_slot = -1;\n"
            "\n"
            "    RtlAcquireSRWLockExclusive( &active_hp_lock );\n"
            "    for (i = 0; i < ARRAY_SIZE(active_host_pages); i++)\n"
            "    {\n"
            "        if (active_host_pages[i].host_page == host_page)\n"
            "        {\n"
            "            int ret = (active_host_pages[i].tid == tid) ? 2 : 0;\n"
            "            RtlReleaseSRWLockExclusive( &active_hp_lock );\n"
            "            return ret;\n"
            "        }\n"
            "        if (free_slot < 0 && !active_host_pages[i].host_page) free_slot = i;\n"
            "    }\n"
            "    if (free_slot >= 0)\n"
            "    {\n"
            "        active_host_pages[free_slot].host_page = host_page;\n"
            "        active_host_pages[free_slot].tid = tid;\n"
            "        RtlReleaseSRWLockExclusive( &active_hp_lock );\n"
            "        return 1;\n"
            "    }\n"
            "    RtlReleaseSRWLockExclusive( &active_hp_lock );\n"
            "    return -1;\n"
            "}\n"
            "\n"
            "void arm64ec_release_host_page( ULONG_PTR host_page )\n"
            "{\n"
            "    DWORD tid = (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread;\n"
            "    int i;\n"
            "\n"
            "    RtlAcquireSRWLockExclusive( &active_hp_lock );\n"
            "    for (i = 0; i < ARRAY_SIZE(active_host_pages); i++)\n"
            "    {\n"
            "        if (active_host_pages[i].host_page == host_page && active_host_pages[i].tid == tid)\n"
            "        {\n"
            "            active_host_pages[i].host_page = 0;\n"
            "            active_host_pages[i].tid = 0;\n"
            "            break;\n"
            "        }\n"
            "    }\n"
            "    RtlReleaseSRWLockExclusive( &active_hp_lock );\n"
            "}\n"
            "\n"
            "BOOL arm64ec_is_host_page_active( ULONG_PTR host_page, DWORD *owner_tid )\n"
            "{\n"
            "    int i;\n"
            "\n"
            "    RtlAcquireSRWLockShared( &active_hp_lock );\n"
            "    for (i = 0; i < ARRAY_SIZE(active_host_pages); i++)\n"
            "    {\n"
            "        if (active_host_pages[i].host_page == host_page)\n"
            "        {\n"
            "            if (owner_tid) *owner_tid = active_host_pages[i].tid;\n"
            "            RtlReleaseSRWLockShared( &active_hp_lock );\n"
            "            return TRUE;\n"
            "        }\n"
            "    }\n"
            "    RtlReleaseSRWLockShared( &active_hp_lock );\n"
            "    return FALSE;\n"
            "}\n"
            "\n"
            "NTSTATUS SYSCALL_API NtProtectVirtualMemory( HANDLE process, PVOID *addr_ptr, SIZE_T *size_ptr,\n"
            "                                             ULONG new_prot, ULONG *old_prot )\n"
            "{\n"
            "    BOOL is_current = RtlIsCurrentProcess( process );\n"
            "    BOOL defer_notify = FALSE;\n"
            "    NTSTATUS status;\n"
            "\n"
            "    if (!enter_syscall_callback())\n"
            "        return syscall_NtProtectVirtualMemory( process, addr_ptr, size_ptr, new_prot, old_prot );\n"
            "\n"
            "    if (is_current && *size_ptr > 0 && *size_ptr <= 0x4000)\n"
            "    {\n"
            "        ULONG_PTR start_hp = (ULONG_PTR)*addr_ptr & ~(ULONG_PTR)0x3fff;\n"
            "        ULONG_PTR end_hp = ((ULONG_PTR)*addr_ptr + *size_ptr - 1) & ~(ULONG_PTR)0x3fff;\n"
            "        if (start_hp == end_hp && arm64ec_is_host_page_active( start_hp, NULL ))\n"
            "            defer_notify = TRUE;\n"
            "    }\n"
            "\n"
            "    if (!is_current) send_cross_process_notification( process, CrossProcessPreVirtualProtect,\n"
            "                                                      *addr_ptr, *size_ptr, 2, new_prot, 0 );\n"
            "    else if (pNotifyMemoryProtect && !defer_notify) pNotifyMemoryProtect( *addr_ptr, *size_ptr, new_prot, FALSE, 0 );\n"
            "\n"
            "    status = syscall_NtProtectVirtualMemory( process, addr_ptr, size_ptr, new_prot, old_prot );\n"
            "\n"
            "    if (!is_current) send_cross_process_notification( process, CrossProcessPostVirtualProtect,\n"
            "                                                      *addr_ptr, *size_ptr, 2, new_prot, status );\n"
            "    else if (pNotifyMemoryProtect && !defer_notify) pNotifyMemoryProtect( *addr_ptr, *size_ptr, new_prot, TRUE, status );\n"
            "\n"
            "    leave_syscall_callback();\n"
            "    return status;\n"
            "}\n"
            "\n"
            "void arm64ec_notify_exec_page( void *addr, SIZE_T size, ULONG protect )\n"
            "{\n"
            "    if (!pNotifyMemoryProtect || !enter_syscall_callback()) return;\n"
            "    pNotifyMemoryProtect( addr, size, protect, FALSE, 0 );\n"
            "    pNotifyMemoryProtect( addr, size, protect, TRUE, STATUS_SUCCESS );\n"
            "    leave_syscall_callback();\n"
            "}"
        )
        s = replace_once(s, target_prot, repl_prot, "signal_arm64ec.c host-page table and NtProtectVirtualMemory")
    elif "} active_host_pages[64];" in s:
        s = s.replace("} active_host_pages[64];", "} active_host_pages[256];", 1)

    return s


def patch_exception_c(s: str) -> str:
    if "wait_host_page_release" in s:
        return s

    wait_fn = (
        "static void wait_host_page_release( ULONG_PTR host_page, DWORD cur_tid )\n"
        "{\n"
        "    DWORD owner_tid = 0;\n"
        "    int tries;\n"
        "    LARGE_INTEGER delay;\n"
        "\n"
        "    delay.QuadPart = -10000; /* 1 ms relative */\n"
        "    for (tries = 0; tries < 500; tries++)\n"
        "    {\n"
        "        if (!arm64ec_is_host_page_active( host_page, &owner_tid ) || owner_tid == cur_tid)\n"
        "            return;\n"
        "        NtYieldExecution();\n"
        "    }\n"
        "    for (tries = 0; tries < 2000; tries++)\n"
        "    {\n"
        "        if (!arm64ec_is_host_page_active( host_page, &owner_tid ) || owner_tid == cur_tid)\n"
        "            return;\n"
        "        NtDelayExecution( FALSE, &delay );\n"
        "    }\n"
        "}\n"
    )
    wait_loop_1 = (
        "                    int tries;\n"
        "                    for (tries = 0; tries < 5000 && arm64ec_is_host_page_active( host_page, NULL ); tries++)\n"
        "                        NtYieldExecution();"
    )
    wait_call_1 = "                    wait_host_page_release( host_page, (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread );"
    wait_loop_2 = (
        "                    int tries;\n"
        "                    for (tries = 0; tries < 5000 && arm64ec_is_host_page_active( host_page, &owner_tid ) && owner_tid != cur_tid; tries++)\n"
        "                        NtYieldExecution();"
    )
    wait_call_2 = "                    wait_host_page_release( host_page, cur_tid );"
    wait_loop_3 = (
        "                        int tries;\n"
        "                        for (tries = 0; tries < 5000 && arm64ec_is_host_page_active( next_hp, NULL ); tries++)\n"
        "                            NtYieldExecution();"
    )
    wait_call_3 = "                        wait_host_page_release( next_hp, (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread );"

    if "prefault_host_page_siblings" in s:
        s = replace_once(
            s,
            "        }\n    }\n}\n#endif\n\n/*******************************************************************\n *\t\tdispatch_exception",
            "        }\n    }\n}\n\n" + wait_fn + "#endif\n\n/*******************************************************************\n *\t\tdispatch_exception",
            "exception.c upgrade wait_host_page_release helper",
        )
        s = replace_once(s, wait_loop_1, wait_call_1, "exception.c upgrade wait loop 1")
        s = replace_once(s, wait_loop_2, wait_call_2, "exception.c upgrade wait loop 2")
        s = replace_once(s, wait_loop_3, wait_call_3, "exception.c upgrade wait loop 3")
        return s

    target_hdr = (
        "/*******************************************************************\n"
        " *\t\tdispatch_exception\n"
        " */\n"
        "NTSTATUS WINAPI dispatch_exception( EXCEPTION_RECORD *rec, CONTEXT *context )\n"
        "{\n"
        "    NTSTATUS status;\n"
        "    DWORD i;"
    )
    repl_hdr = (
        "#ifdef __arm64ec__\n"
        "/* On 16 KB host-page systems (macOS ARM64), unprotecting a single 4 KB sub-page inside a\n"
        " * 16 KB host page exposes its sibling PAGE_NOACCESS 4 KB sub-pages to hardware reads,\n"
        " * allowing reads across a 4 KB boundary (e.g. jump tables) to bypass demand-decrypting VEHs.\n"
        " * Materialize the remaining PAGE_NOACCESS 4 KB sub-pages of the same MEM_IMAGE host page\n"
        " * through the VEH list right after the VEH handles the initial fault. */\n"
        "static void prefault_host_page_siblings( const EXCEPTION_RECORD *rec, const CONTEXT *context,\n"
        "                                         void *alloc_base )\n"
        "{\n"
        "    MEMORY_BASIC_INFORMATION mbi;\n"
        "    ULONG_PTR fault_addr = rec->ExceptionInformation[1];\n"
        "    ULONG_PTR page = fault_addr & ~(ULONG_PTR)0xfff;\n"
        "    ULONG_PTR host_page = page & ~(ULONG_PTR)0x3fff;\n"
        "    ULONG_PTR sub;\n"
        "\n"
        "    if (NtQueryVirtualMemory( GetCurrentProcess(), (void *)page, MemoryBasicInformation,\n"
        "                              &mbi, sizeof(mbi), NULL ))\n"
        "        return;\n"
        "    if ((mbi.Type != MEM_IMAGE && mbi.Type != MEM_MAPPED) || mbi.State != MEM_COMMIT ||\n"
        "        (mbi.Protect & 0xff) == PAGE_NOACCESS || (mbi.Protect & PAGE_GUARD))\n"
        "        return;\n"
        "\n"
        "    for (sub = host_page; sub < host_page + 0x4000; sub += 0x1000)\n"
        "    {\n"
        "        EXCEPTION_RECORD sub_rec;\n"
        "        CONTEXT sub_ctx;\n"
        "\n"
        "        if (sub == page) continue;\n"
        "        if (NtQueryVirtualMemory( GetCurrentProcess(), (void *)sub, MemoryBasicInformation,\n"
        "                                  &mbi, sizeof(mbi), NULL ))\n"
        "            continue;\n"
        "        if ((mbi.Type != MEM_IMAGE && mbi.Type != MEM_MAPPED) || mbi.State != MEM_COMMIT ||\n"
        "            mbi.AllocationBase != alloc_base || (mbi.Protect & 0xff) != PAGE_NOACCESS)\n"
        "            continue;\n"
        "\n"
        "        sub_rec = *rec;\n"
        "        sub_rec.ExceptionFlags = 0;\n"
        "        sub_rec.ExceptionRecord = NULL;\n"
        "        sub_rec.ExceptionAddress = (void *)sub;\n"
        "        sub_rec.NumberParameters = 2;\n"
        "        sub_rec.ExceptionInformation[0] = rec->ExceptionInformation[0];\n"
        "        sub_rec.ExceptionInformation[1] = sub;\n"
        "\n"
        "        sub_ctx = *context;\n"
        "        sub_ctx.Rip = sub;\n"
        "        TRACE( \"prefaulting sibling %p (host_page %p)\\n\", (void *)sub, (void *)host_page );\n"
        "        call_vectored_handlers( &sub_rec, &sub_ctx );\n"
        "        if (!NtQueryVirtualMemory( GetCurrentProcess(), (void *)sub, MemoryBasicInformation,\n"
        "                                   &mbi, sizeof(mbi), NULL ) &&\n"
        "            (mbi.Protect & 0xff) == PAGE_NOACCESS)\n"
        "        {\n"
        "            sub_rec.ExceptionInformation[0] = (rec->ExceptionInformation[0] == EXCEPTION_EXECUTE_FAULT)\n"
        "                ? EXCEPTION_READ_FAULT : EXCEPTION_EXECUTE_FAULT;\n"
        "            call_vectored_handlers( &sub_rec, &sub_ctx );\n"
        "            if (!NtQueryVirtualMemory( GetCurrentProcess(), (void *)sub, MemoryBasicInformation,\n"
        "                                       &mbi, sizeof(mbi), NULL ) &&\n"
        "                (mbi.Protect & 0xff) == PAGE_NOACCESS)\n"
        "            {\n"
        "                ERR( \"arm64ec: sibling prefault %p stayed PAGE_NOACCESS (host_page %p)\\n\",\n"
        "                     (void *)sub, (void *)host_page );\n"
        "                continue;\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "}\n"
        "\n"
        "static void notify_host_page_exec_siblings( ULONG_PTR host_page )\n"
        "{\n"
        "    ULONG_PTR sub;\n"
        "    MEMORY_BASIC_INFORMATION mbi;\n"
        "\n"
        "    for (sub = host_page; sub < host_page + 0x4000; sub += 0x1000)\n"
        "    {\n"
        "        if (!NtQueryVirtualMemory( GetCurrentProcess(), (void *)sub, MemoryBasicInformation,\n"
        "                                   &mbi, sizeof(mbi), NULL ) &&\n"
        "            mbi.State == MEM_COMMIT &&\n"
        "            (mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) &&\n"
        "            !(mbi.Protect & PAGE_GUARD))\n"
        "        {\n"
        "            arm64ec_notify_exec_page( (void *)sub, 0x1000, mbi.Protect );\n"
        "        }\n"
        "    }\n"
        "}\n\n"
        + wait_fn +
        "#endif\n"
        "\n"
        "/*******************************************************************\n"
        " *\t\tdispatch_exception\n"
        " */\n"
        "NTSTATUS WINAPI dispatch_exception( EXCEPTION_RECORD *rec, CONTEXT *context )\n"
        "{\n"
        "    NTSTATUS status;\n"
        "    DWORD i;\n"
        "#ifdef __arm64ec__\n"
        "    void *noaccess_image_base = NULL;\n"
        "    ULONG_PTR claimed_host_page = 0;\n"
        "#endif"
    )
    s = replace_once(s, target_hdr, repl_hdr, "exception.c helpers")

    target_veh = (
        "    if (call_vectored_handlers( rec, context ) == EXCEPTION_CONTINUE_EXECUTION)\n"
        "        NtContinue( context, FALSE );"
    )
    repl_veh = (
        "#ifdef __arm64ec__\n"
        "    if (rec->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && rec->NumberParameters >= 2)\n"
        "    {\n"
        "        MEMORY_BASIC_INFORMATION mbi;\n"
        "        ULONG_PTR fault_addr = rec->ExceptionInformation[1];\n"
        "        ULONG_PTR page = fault_addr & ~(ULONG_PTR)0xfff;\n"
        "\n"
        "        if (!NtQueryVirtualMemory( GetCurrentProcess(), (void *)page, MemoryBasicInformation,\n"
        "                                   &mbi, sizeof(mbi), NULL ) &&\n"
        "            (mbi.Type == MEM_IMAGE || mbi.Type == MEM_MAPPED) && mbi.State == MEM_COMMIT)\n"
        "        {\n"
        "            DWORD base_prot = mbi.Protect & 0xff;\n"
        "            if (base_prot == PAGE_NOACCESS)\n"
        "            {\n"
        "                ULONG_PTR host_page = page & ~(ULONG_PTR)0x3fff;\n"
        "                int acq = arm64ec_acquire_host_page( host_page );\n"
        "                if (acq == 0)\n"
        "                {\n"
        "                    wait_host_page_release( host_page, (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread );\n"
        "                    if (!NtQueryVirtualMemory( GetCurrentProcess(), (void *)page, MemoryBasicInformation,\n"
        "                                               &mbi, sizeof(mbi), NULL ) &&\n"
        "                        (mbi.Protect & 0xff) != PAGE_NOACCESS)\n"
        "                    {\n"
        "                        NtContinue( context, FALSE );\n"
        "                    }\n"
        "                    acq = arm64ec_acquire_host_page( host_page );\n"
        "                }\n"
        "                if (acq == 1) claimed_host_page = host_page;\n"
        "                noaccess_image_base = mbi.AllocationBase;\n"
        "            }\n"
        "            else if (rec->ExceptionInformation[0] == EXCEPTION_EXECUTE_FAULT &&\n"
        "                     (base_prot == PAGE_EXECUTE || base_prot == PAGE_EXECUTE_READ ||\n"
        "                      base_prot == PAGE_EXECUTE_READWRITE || base_prot == PAGE_EXECUTE_WRITECOPY))\n"
        "            {\n"
        "                ULONG_PTR host_page = page & ~(ULONG_PTR)0x3fff;\n"
        "                DWORD owner_tid = 0;\n"
        "                DWORD cur_tid = (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread;\n"
        "                ULONG_PTR next_page = page + 0x1000;\n"
        "                MEMORY_BASIC_INFORMATION next_mbi;\n"
        "\n"
        "                if (arm64ec_is_host_page_active( host_page, &owner_tid ) && owner_tid != cur_tid)\n"
        "                {\n"
        "                    wait_host_page_release( host_page, cur_tid );\n"
        "                    NtContinue( context, FALSE );\n"
        "                }\n"
        "\n"
        "                if ((fault_addr & 0xfff) >= 0xff0 &&\n"
        "                    !NtQueryVirtualMemory( GetCurrentProcess(), (void *)next_page, MemoryBasicInformation,\n"
        "                                           &next_mbi, sizeof(next_mbi), NULL ) &&\n"
        "                    (next_mbi.Type == MEM_IMAGE || next_mbi.Type == MEM_MAPPED) &&\n"
        "                    next_mbi.State == MEM_COMMIT && (next_mbi.Protect & 0xff) == PAGE_NOACCESS)\n"
        "                {\n"
        "                    ULONG_PTR next_hp = next_page & ~(ULONG_PTR)0x3fff;\n"
        "                    int next_acq;\n"
        "                    EXCEPTION_RECORD next_rec = *rec;\n"
        "                    CONTEXT next_ctx = *context;\n"
        "                    LONG next_res;\n"
        "\n"
        "                    next_acq = arm64ec_acquire_host_page( next_hp );\n"
        "                    if (next_acq == 0)\n"
        "                    {\n"
        "                        wait_host_page_release( next_hp, (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread );\n"
        "                        NtContinue( context, FALSE );\n"
        "                    }\n"
        "                    ERR( \"arm64ec: cross-page exec fault at %p -> prefaulting next page %p\\n\",\n"
        "                         (void *)fault_addr, (void *)next_page );\n"
        "                    next_rec.ExceptionInformation[1] = next_page;\n"
        "                    next_res = call_vectored_handlers( &next_rec, &next_ctx );\n"
        "                    if (next_res == EXCEPTION_CONTINUE_EXECUTION)\n"
        "                    {\n"
        "                        prefault_host_page_siblings( &next_rec, &next_ctx, next_mbi.AllocationBase );\n"
        "                        if (next_acq == 1)\n"
        "                        {\n"
        "                            notify_host_page_exec_siblings( next_hp );\n"
        "                            arm64ec_release_host_page( next_hp );\n"
        "                        }\n"
        "                        NtContinue( context, FALSE );\n"
        "                    }\n"
        "                    if (next_acq == 1)\n"
        "                        arm64ec_release_host_page( next_hp );\n"
        "                }\n"
        "                else\n"
        "                {\n"
        "                    static RTL_SRWLOCK resync_lock = RTL_SRWLOCK_INIT;\n"
        "                    static struct {\n"
        "                        DWORD tid;\n"
        "                        ULONG_PTR last_addr;\n"
        "                        int count;\n"
        "                    } resync_state[64];\n"
        "                    DWORD tid = (DWORD)(ULONG_PTR)NtCurrentTeb()->ClientId.UniqueThread;\n"
        "                    unsigned int slot = (tid >> 2) & 63;\n"
        "                    int count;\n"
        "\n"
        "                    RtlAcquireSRWLockExclusive( &resync_lock );\n"
        "                    if (resync_state[slot].tid != tid || resync_state[slot].last_addr != fault_addr)\n"
        "                    {\n"
        "                        resync_state[slot].tid = tid;\n"
        "                        resync_state[slot].last_addr = fault_addr;\n"
        "                        resync_state[slot].count = 0;\n"
        "                    }\n"
        "                    count = ++resync_state[slot].count;\n"
        "                    RtlReleaseSRWLockExclusive( &resync_lock );\n"
        "\n"
        "                    if (count <= 2)\n"
        "                    {\n"
        "                        TRACE( \"arm64ec: exec fault on already-exec page %p (prot=%#lx, try=%d), resyncing FEX\\n\",\n"
        "                             (void *)fault_addr, (unsigned long)mbi.Protect, count );\n"
        "                        prefault_host_page_siblings( rec, context, mbi.AllocationBase );\n"
        "                        notify_host_page_exec_siblings( host_page );\n"
        "                        NtContinue( context, FALSE );\n"
        "                    }\n"
        "                    else if (count == 3)\n"
        "                    {\n"
        "                        ERR( \"arm64ec: resync exhausted for %p (next_page=%p)\\n\",\n"
        "                             (void *)fault_addr, (void *)next_page );\n"
        "                    }\n"
        "                }\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "#endif\n"
        "\n"
        "#ifdef __arm64ec__\n"
        "    if (call_vectored_handlers( rec, context ) == EXCEPTION_CONTINUE_EXECUTION)\n"
        "    {\n"
        "        if (noaccess_image_base)\n"
        "            prefault_host_page_siblings( rec, context, noaccess_image_base );\n"
        "        if (claimed_host_page)\n"
        "        {\n"
        "            notify_host_page_exec_siblings( claimed_host_page );\n"
        "            arm64ec_release_host_page( claimed_host_page );\n"
        "        }\n"
        "        NtContinue( context, FALSE );\n"
        "    }\n"
        "    if (claimed_host_page)\n"
        "        arm64ec_release_host_page( claimed_host_page );\n"
        "#else\n"
        "    if (call_vectored_handlers( rec, context ) == EXCEPTION_CONTINUE_EXECUTION)\n"
        "    {\n"
        "        NtContinue( context, FALSE );\n"
        "    }\n"
        "#endif"
    )
    return replace_once(s, target_veh, repl_veh, "exception.c dispatch_exception")


def patch_winemac_window_c(s: str) -> str:
    if "finewine_d3dmetal_init_display_devices" in s:
        return s

    s = replace_once(
        s,
        "void macdrv_DestroyWindow(HWND hwnd)",
        "static void finewine_dxmt_destroy_window(HWND hwnd);\n\n/***********************************************************************\n *              DestroyWindow   (MACDRV.@)\n */\nvoid macdrv_DestroyWindow(HWND hwnd)",
        "window.c destroy forward decl",
    )
    # Remove duplicate comment header right above DestroyWindow when target already had one
    s = s.replace(
        "/***********************************************************************\n *              DestroyWindow   (MACDRV.@)\n */\nstatic void finewine_dxmt_destroy_window(HWND hwnd);\n\n/***********************************************************************\n *              DestroyWindow   (MACDRV.@)\n */\nvoid macdrv_DestroyWindow(HWND hwnd)",
        "static void finewine_dxmt_destroy_window(HWND hwnd);\n\n/***********************************************************************\n *              DestroyWindow   (MACDRV.@)\n */\nvoid macdrv_DestroyWindow(HWND hwnd)",
    )
    s = replace_once(
        s,
        "    macdrv_live_controls_destroyed(hwnd);",
        "    macdrv_live_controls_destroyed(hwnd);\n    finewine_dxmt_destroy_window(hwnd);",
        "window.c macdrv_DestroyWindow hook",
    )
    s = replace_once(
        s,
        "/***********************************************************************\n *              WindowPosChanged   (MACDRV.@)\n */",
        "static void finewine_dxmt_update_views(HWND hwnd);\n\n/***********************************************************************\n *              WindowPosChanged   (MACDRV.@)\n */",
        "window.c update_views forward decl",
    )
    s = replace_once(
        s,
        "    macdrv_live_controls_window_changed(hwnd);\n}",
        "    macdrv_live_controls_window_changed(hwnd);\n    finewine_dxmt_update_views(hwnd);\n}",
        "window.c macdrv_WindowPosChanged hook",
    )
    s = replace_once(
        s,
        "/* Whether a client view is one DXMT is presenting into (see macdrv_surface_flush). */",
        "static void finewine_dxmt_update_views(HWND hwnd)\n"
        "{\n"
        "    struct client_surface *surfaces[ARRAY_SIZE(finewine_dxmt_views)];\n"
        "    unsigned int orders[ARRAY_SIZE(finewine_dxmt_views)];\n"
        "    unsigned int i, j, count = 0;\n"
        "\n"
        "    pthread_mutex_lock(&finewine_dxmt_mutex);\n"
        "    for (i = 0; i < ARRAY_SIZE(finewine_dxmt_views); i++)\n"
        "    {\n"
        "        struct client_surface *s = finewine_dxmt_views[i].surface;\n"
        "        if (!s || !finewine_dxmt_views[i].metal_view) continue;\n"
        "        if (s->hwnd == hwnd || s->toplevel == hwnd)\n"
        "        {\n"
        "            client_surface_add_ref(s);\n"
        "            surfaces[count] = s;\n"
        "            orders[count] = finewine_dxmt_views[i].order;\n"
        "            count++;\n"
        "        }\n"
        "    }\n"
        "    pthread_mutex_unlock(&finewine_dxmt_mutex);\n"
        "\n"
        "    for (i = 1; i < count; i++)\n"
        "    {\n"
        "        struct client_surface *s = surfaces[i];\n"
        "        unsigned int o = orders[i];\n"
        "        j = i;\n"
        "        while (j > 0 && orders[j - 1] > o)\n"
        "        {\n"
        "            surfaces[j] = surfaces[j - 1];\n"
        "            orders[j] = orders[j - 1];\n"
        "            j--;\n"
        "        }\n"
        "        surfaces[j] = s;\n"
        "        orders[j] = o;\n"
        "    }\n"
        "\n"
        "    for (i = 0; i < count; i++)\n"
        "    {\n"
        "        client_surface_present(surfaces[i]);\n"
        "        client_surface_release(surfaces[i]);\n"
        "    }\n"
        "}\n\n"
        "/* Whether a client view is one DXMT is presenting into (see macdrv_surface_flush). */",
        "window.c finewine_dxmt_update_views",
    )

    target_get_release = (
        "static struct finewine_dxmt_win_data *finewine_dxmt_get_win_data(HWND hwnd)\n"
        "{\n"
        "    struct finewine_dxmt_win_data *ret;\n"
        "    struct client_surface *client;\n"
        "    unsigned int i;\n"
        "\n"
        "    /* never NULL: DXMT reads the result without looking */\n"
        "    if (!(ret = calloc(1, sizeof(*ret)))) abort();\n"
        "    ret->hwnd = hwnd;\n"
        "    if (!(client = macdrv_CreateClientSurface(hwnd, 0, FALSE))) return ret;\n"
        "\n"
        "    ret->surface = client;\n"
        "    ret->client_cocoa_view = ret->cocoa_view = impl_from_client_surface(client)->cocoa_view;\n"
        "    ret->cocoa_window = macdrv_get_cocoa_window(hwnd, FALSE);\n"
        "\n"
        "    pthread_mutex_lock(&finewine_dxmt_mutex);\n"
        "    for (i = 0; i < ARRAY_SIZE(finewine_dxmt_views); i++)\n"
        "    {\n"
        "        if (finewine_dxmt_views[i].surface) continue;\n"
        "        finewine_dxmt_views[i].surface = client;\n"
        "        finewine_dxmt_views[i].client_view = ret->client_cocoa_view;\n"
        "        finewine_dxmt_views[i].metal_view = NULL;\n"
        "        finewine_dxmt_views[i].order = ++finewine_dxmt_order;\n"
        "        break;\n"
        "    }\n"
        "    pthread_mutex_unlock(&finewine_dxmt_mutex);\n"
        "    if (i == ARRAY_SIZE(finewine_dxmt_views))\n"
        "    {\n"
        "        /* no room to remember it: do without, DXMT reports the failure */\n"
        "        client_surface_release(client);\n"
        "        ret->surface = NULL;\n"
        "        ret->client_cocoa_view = ret->cocoa_view = NULL;\n"
        "    }\n"
        "    return ret;\n"
        "}\n"
        "\n"
        "static void finewine_dxmt_release_win_data(struct finewine_dxmt_win_data *data)\n"
        "{\n"
        "    struct client_surface *unused = NULL;\n"
        "    unsigned int i;\n"
        "\n"
        "    if (!data) return;\n"
        "    /* a surface no Metal view was made in is not needed */\n"
        "    pthread_mutex_lock(&finewine_dxmt_mutex);\n"
        "    for (i = 0; i < ARRAY_SIZE(finewine_dxmt_views); i++)\n"
        "    {\n"
        "        if (!data->surface || finewine_dxmt_views[i].surface != data->surface) continue;\n"
        "        if (!finewine_dxmt_views[i].metal_view)\n"
        "        {\n"
        "            unused = finewine_dxmt_views[i].surface;\n"
        "            memset(&finewine_dxmt_views[i], 0, sizeof(finewine_dxmt_views[i]));\n"
        "        }\n"
        "        break;\n"
        "    }\n"
        "    pthread_mutex_unlock(&finewine_dxmt_mutex);\n"
        "    if (unused) client_surface_release(unused);\n"
        "    free(data);\n"
        "}"
    )
    repl_get_release = (
        "static void finewine_dxmt_destroy_window(HWND hwnd)\n"
        "{\n"
        "    struct client_surface *unused[ARRAY_SIZE(finewine_dxmt_views)];\n"
        "    unsigned int i, count = 0;\n"
        "\n"
        "    pthread_mutex_lock(&finewine_dxmt_mutex);\n"
        "    for (i = 0; i < ARRAY_SIZE(finewine_dxmt_views); i++)\n"
        "    {\n"
        "        struct client_surface *s = finewine_dxmt_views[i].surface;\n"
        "        if (!s || finewine_dxmt_views[i].metal_view || s->hwnd != hwnd) continue;\n"
        "        unused[count++] = s;\n"
        "        memset(&finewine_dxmt_views[i], 0, sizeof(finewine_dxmt_views[i]));\n"
        "    }\n"
        "    pthread_mutex_unlock(&finewine_dxmt_mutex);\n"
        "\n"
        "    for (i = 0; i < count; i++)\n"
        "        client_surface_release(unused[i]);\n"
        "}\n"
        "\n"
        "static struct finewine_dxmt_win_data *finewine_dxmt_get_win_data(HWND hwnd)\n"
        "{\n"
        "    struct finewine_dxmt_win_data *ret;\n"
        "    struct client_surface *client;\n"
        "    unsigned int i;\n"
        "\n"
        "    /* never NULL: DXMT reads the result without looking */\n"
        "    if (!(ret = calloc(1, sizeof(*ret)))) abort();\n"
        "    ret->hwnd = hwnd;\n"
        "\n"
        "    pthread_mutex_lock(&finewine_dxmt_mutex);\n"
        "    for (i = 0; i < ARRAY_SIZE(finewine_dxmt_views); i++)\n"
        "    {\n"
        "        struct client_surface *s = finewine_dxmt_views[i].surface;\n"
        "        if (!s || s->hwnd != hwnd || finewine_dxmt_views[i].metal_view) continue;\n"
        "        ret->surface = s;\n"
        "        ret->client_cocoa_view = ret->cocoa_view = finewine_dxmt_views[i].client_view;\n"
        "        finewine_dxmt_views[i].order = ++finewine_dxmt_order;\n"
        "        pthread_mutex_unlock(&finewine_dxmt_mutex);\n"
        "        ret->cocoa_window = macdrv_get_cocoa_window(hwnd, FALSE);\n"
        "        return ret;\n"
        "    }\n"
        "    pthread_mutex_unlock(&finewine_dxmt_mutex);\n"
        "\n"
        "    if (!(client = macdrv_CreateClientSurface(hwnd, 0, FALSE))) return ret;\n"
        "\n"
        "    ret->surface = client;\n"
        "    ret->client_cocoa_view = ret->cocoa_view = impl_from_client_surface(client)->cocoa_view;\n"
        "    ret->cocoa_window = macdrv_get_cocoa_window(hwnd, FALSE);\n"
        "\n"
        "    pthread_mutex_lock(&finewine_dxmt_mutex);\n"
        "    for (i = 0; i < ARRAY_SIZE(finewine_dxmt_views); i++)\n"
        "    {\n"
        "        if (finewine_dxmt_views[i].surface) continue;\n"
        "        finewine_dxmt_views[i].surface = client;\n"
        "        finewine_dxmt_views[i].client_view = ret->client_cocoa_view;\n"
        "        finewine_dxmt_views[i].metal_view = NULL;\n"
        "        finewine_dxmt_views[i].order = ++finewine_dxmt_order;\n"
        "        break;\n"
        "    }\n"
        "    pthread_mutex_unlock(&finewine_dxmt_mutex);\n"
        "    if (i == ARRAY_SIZE(finewine_dxmt_views))\n"
        "    {\n"
        "        /* no room to remember it: do without, DXMT reports the failure */\n"
        "        client_surface_release(client);\n"
        "        ret->surface = NULL;\n"
        "        ret->client_cocoa_view = ret->cocoa_view = NULL;\n"
        "    }\n"
        "    return ret;\n"
        "}\n"
        "\n"
        "static void finewine_dxmt_release_win_data(struct finewine_dxmt_win_data *data)\n"
        "{\n"
        "    free(data);\n"
        "}"
    )
    s = replace_once(s, target_get_release, repl_get_release, "window.c get/release_win_data")

    target_tbl = (
        "} macdrv_functions =\n"
        "{\n"
        "    NULL,\n"
        "    finewine_dxmt_get_win_data,\n"
        "    finewine_dxmt_release_win_data,\n"
        "    macdrv_get_cocoa_window,\n"
        "    macdrv_create_metal_device,\n"
        "    macdrv_release_metal_device,\n"
        "    finewine_dxmt_create_metal_view,\n"
        "    macdrv_view_get_metal_layer,\n"
        "    finewine_dxmt_release_metal_view,\n"
        "    NULL,\n"
        "};"
    )
    repl_tbl = (
        "static void finewine_d3dmetal_init_display_devices(BOOL force)\n"
        "{\n"
        "    (void)force;\n"
        "}\n"
        "\n"
        "extern void OnMainThread(dispatch_block_t block);\n"
        "\n"
        "} macdrv_functions =\n"
        "{\n"
        "    finewine_d3dmetal_init_display_devices,\n"
        "    finewine_dxmt_get_win_data,\n"
        "    finewine_dxmt_release_win_data,\n"
        "    macdrv_get_cocoa_window,\n"
        "    macdrv_create_metal_device,\n"
        "    macdrv_release_metal_device,\n"
        "    finewine_dxmt_create_metal_view,\n"
        "    macdrv_view_get_metal_layer,\n"
        "    finewine_dxmt_release_metal_view,\n"
        "    OnMainThread,\n"
        "};"
    )
    # Place static helper and extern OnMainThread before struct declaration rather than inside it
    target_struct_hdr = (
        "/* The members and their order are DXMT's (src/winemetal/unix/winemetal_unix.c); it uses the\n"
        " * window data pair and the three Metal view functions. */\n"
        "__attribute__((visibility(\"default\"), used))\n"
        "struct"
    )
    repl_struct_hdr = (
        "static void finewine_d3dmetal_init_display_devices(BOOL force)\n"
        "{\n"
        "    (void)force;\n"
        "}\n"
        "\n"
        "extern void OnMainThread(dispatch_block_t block);\n"
        "\n"
        + target_struct_hdr
    )
    s = replace_once(s, target_struct_hdr, repl_struct_hdr, "window.c D3DMetal helpers")
    repl_tbl_clean = (
        "} macdrv_functions =\n"
        "{\n"
        "    finewine_d3dmetal_init_display_devices,\n"
        "    finewine_dxmt_get_win_data,\n"
        "    finewine_dxmt_release_win_data,\n"
        "    macdrv_get_cocoa_window,\n"
        "    macdrv_create_metal_device,\n"
        "    macdrv_release_metal_device,\n"
        "    finewine_dxmt_create_metal_view,\n"
        "    macdrv_view_get_metal_layer,\n"
        "    finewine_dxmt_release_metal_view,\n"
        "    OnMainThread,\n"
        "};"
    )
    s = replace_once(s, target_tbl, repl_tbl_clean, "window.c macdrv_functions table")
    return s


def patch_winemac_cocoa_h(s: str) -> str:
    if "extern double mouse_scale;" in s:
        return s
    return replace_once(
        s,
        "extern bool raw_mouse;",
        "extern bool raw_mouse;\nextern double mouse_scale;",
        "macdrv_cocoa.h mouse_scale declaration",
    )


def patch_winemac_main_c(s: str) -> str:
    if "FINEWINE_MOUSE_SCALE" in s:
        return s
    s = replace_once(
        s,
        "bool raw_mouse = false;",
        "bool raw_mouse = false;\ndouble mouse_scale = 1.0;",
        "macdrv_main.c mouse_scale definition",
    )
    target = (
        "        const char *value = getenv(\"FINEWINE_RAW_MOUSE\");\n"
        "        raw_mouse = value && !strcmp(value, \"1\");\n"
        "    }"
    )
    replacement = (
        "        const char *value = getenv(\"FINEWINE_RAW_MOUSE\");\n"
        "        raw_mouse = value && !strcmp(value, \"1\");\n"
        "    }\n"
        "\n"
        "    {\n"
        "        const char *value = getenv(\"FINEWINE_MOUSE_SCALE\");\n"
        "        if (value && *value)\n"
        "        {\n"
        "            char *end = NULL;\n"
        "            double v = strtod(value, &end);\n"
        "            if (end != value && !*end && v >= 0.1 && v <= 10.0)\n"
        "                mouse_scale = v;\n"
        "        }\n"
        "    }"
    )
    return replace_once(s, target, replacement, "macdrv_main.c FINEWINE_MOUSE_SCALE env")


def patch_winemac_gcmouse_m(s: str) -> str:
    if "mouse_scale" in s:
        return s
    target = (
        "        remainder_x += delta_x;\n"
        "        remainder_y -= delta_y;"
    )
    replacement = (
        "        double scale = (retina_on ? 2.0 : 1.0) * mouse_scale;\n"
        "        remainder_x += delta_x * scale;\n"
        "        remainder_y -= delta_y * scale;"
    )
    return replace_once(s, target, replacement, "cocoa_gcmouse.m retina and mouse_scale")


def patch_winemac_app_m(s: str) -> str:
    if "mouse_scale" in s:
        return s
    return replace_once(
        s,
        "double scale = retina_on ? 2 : 1;",
        "double scale = (retina_on ? 2.0 : 1.0) * mouse_scale;",
        "cocoa_app.m mouse_scale",
    )


def patch_wine_src(wine_dir: str) -> None:
    targets = [
        ("dlls/ntdll/ntdll_misc.h", patch_ntdll_misc_h),
        ("dlls/ntdll/signal_arm64ec.c", patch_signal_arm64ec_c),
        ("dlls/ntdll/exception.c", patch_exception_c),
        ("dlls/winemac.drv/window.c", patch_winemac_window_c),
        ("dlls/winemac.drv/macdrv_cocoa.h", patch_winemac_cocoa_h),
        ("dlls/winemac.drv/macdrv_main.c", patch_winemac_main_c),
        ("dlls/winemac.drv/cocoa_gcmouse.m", patch_winemac_gcmouse_m),
        ("dlls/winemac.drv/cocoa_app.m", patch_winemac_app_m),
    ]
    for rel, fn in targets:
        p = os.path.join(wine_dir, rel)
        changed = edit_file(p, fn)
        print(f"  {rel}: {'updated' if changed else 'ok'}")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--finewine-dir", help="Path to FineWine repository")
    ap.add_argument("--wine-src", help="Path to FineWine Wine source tree")
    args = ap.parse_args()
    if not args.finewine_dir and not args.wine_src:
        ap.error("pass at least one of --finewine-dir or --wine-src")
    if args.finewine_dir:
        patch_finewine_repo(args.finewine_dir)
    if args.wine_src:
        patch_wine_src(args.wine_src)
    return 0


if __name__ == "__main__":
    sys.exit(main())
