# SPDX-FileCopyrightText: 2026 Alexey Tkachenko
# SPDX-License-Identifier: MIT

nom_lib(config_types IMPORT_STD STATIC
    MODULES config_types/config_types.cppm config_types/cfg_path.cppm
    HEADERS util/detail/resolve_home_prefix.h)

nom_lib(base_compiler_workarounds HEADERS util/compiler_workarounds.h)
nom_lib(base_enum HEADERS util/enum.h)
nom_lib(base_force_inline HEADERS util/force_inline.h)
nom_lib(util IMPORT_STD STATIC
    MODULES util/util.cppm util/clock.cppm util/url.cppm util/resolve_home_prefix.cppm util/fstream.cppm
    SOURCES util/url.cpp util/resolve_home_prefix.cpp util/fstream.cpp
    PUBLIC_DEPS nom::base_enum nom::base_force_inline nom::base_compiler_workarounds
    PRIVATE_DEPS Boost::url Boost::iostreams)
set_target_properties(config_types util PROPERTIES POSITION_INDEPENDENT_CODE ON)
set_target_properties(util PROPERTIES OUTPUT_NAME nom_util)

nom_install_package(TARGETS config_types util base_enum base_force_inline base_compiler_workarounds
    DEPENDENCIES "Boost 1.90 CONFIG COMPONENTS url iostreams")
