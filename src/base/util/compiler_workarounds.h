// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#pragma once

#if defined(__GNUC__) && __GNUC__ == 16 && !defined(__clang__)
#define NOM_GCC16_NOINLINE [[gnu::noinline]]
#define NOM_GCC16_DETAIL_DIAGNOSTIC(directive) _Pragma(#directive)
#define NOM_GCC16_IGNORE_BEGIN(option)                                                                                 \
    NOM_GCC16_DETAIL_DIAGNOSTIC(GCC diagnostic push) NOM_GCC16_DETAIL_DIAGNOSTIC(GCC diagnostic ignored option)
#define NOM_GCC16_IGNORE_END NOM_GCC16_DETAIL_DIAGNOSTIC(GCC diagnostic pop)
#else
#define NOM_GCC16_NOINLINE
#define NOM_GCC16_IGNORE_BEGIN(option)
#define NOM_GCC16_IGNORE_END
#endif

#define NOM_GCC16_IGNORE_MAYBE_UNINITIALIZED(...)                                                                      \
    NOM_GCC16_IGNORE_BEGIN("-Wmaybe-uninitialized") __VA_ARGS__ NOM_GCC16_IGNORE_END
