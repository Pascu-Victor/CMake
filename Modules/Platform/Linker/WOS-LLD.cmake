include_guard()

include(Platform/Linker/WOS-GNU)

macro(__wos_linker_lld lang)
  __wos_linker_gnu(${lang})
  set(CMAKE_${lang}_PLATFORM_LINKER_ID LLD)
  set(CMAKE_${lang}_LINK_LIBRARIES_PROCESSING ORDER=REVERSE DEDUPLICATION=ALL)
endmacro()
