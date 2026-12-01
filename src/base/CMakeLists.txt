# SPDX-FileCopyrightText: 2026 Alexey Tkachenko
# SPDX-License-Identifier: MIT

nom_lib(config_types IMPORT_STD STATIC
    MODULES config_types/config_types.cppm config_types/config_path.cppm
    SOURCES config_types/config_path.cpp)
target_include_directories(config_types PRIVATE ${PROJECT_SOURCE_DIR}/src)

nom_lib(base_enum HEADERS util/enum.h)
nom_lib(base_force_inline HEADERS util/force_inline.h)
nom_lib(util IMPORT_STD STATIC
    MODULES util/util.cppm util/url.cppm util/resolve_home_prefix.cppm util/fstream.cppm
    SOURCES util/url.cpp util/resolve_home_prefix.cpp util/fstream.cpp
    PUBLIC_DEPS nom::base_enum nom::base_force_inline
    PRIVATE_DEPS Boost::url Boost::iostreams)
set_target_properties(config_types util PROPERTIES POSITION_INDEPENDENT_CODE ON)
set_target_properties(util PROPERTIES OUTPUT_NAME nom_util)

nom_install_package(TARGETS config_types util base_enum base_force_inline
    DEPENDENCIES "Boost 1.90 CONFIG COMPONENTS url iostreams")
