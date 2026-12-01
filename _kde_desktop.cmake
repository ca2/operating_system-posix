

if(KDE_DESKTOP)
   if(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
      find_program(PLASMASHELL_EXECUTABLE plasmashell REQUIRED)
      # The installed package reports the version without starting a Qt application.
      execute_process(COMMAND pkg which -q "${PLASMASHELL_EXECUTABLE}"
         OUTPUT_VARIABLE PLASMA_PACKAGE OUTPUT_STRIP_TRAILING_WHITESPACE
         COMMAND_ERROR_IS_FATAL ANY)
      execute_process(COMMAND pkg query "%v" "${PLASMA_PACKAGE}"
         OUTPUT_VARIABLE PLASMA_VERSION OUTPUT_STRIP_TRAILING_WHITESPACE
         COMMAND_ERROR_IS_FATAL ANY)
   else()
      execute_process(COMMAND plasmashell --version
         OUTPUT_VARIABLE PLASMA_VERSION OUTPUT_STRIP_TRAILING_WHITESPACE
         COMMAND_ERROR_IS_FATAL ANY)
   endif()
   string(REGEX MATCH "[0-9]+(\\.[0-9]+)+" PLASMA_RELEASE "${PLASMA_VERSION}")
   if(PLASMA_RELEASE STREQUAL "")
      message(FATAL_ERROR "Cannot determine the Plasma version from '${PLASMA_VERSION}'.")
   endif()
   message(STATUS "PLASMA_RELEASE is ${PLASMA_RELEASE}")
   string(REGEX MATCH "^[0-9]+" PLASMA_RELEASE_MAJOR "${PLASMA_RELEASE}")
   message(STATUS "PLASMA_RELEASE_MAJOR is ${PLASMA_RELEASE_MAJOR}")
   if(${PLASMA_RELEASE_MAJOR} GREATER_EQUAL "6")
      set(PLASMA_RELEASE_MAJOR "6")
      set(HAS_KDE6 TRUE)
      set(HAS_KDE5 FALSE)
      set(HAS_Q6 TRUE)
      set(HAS_Q5 FALSE)
      add_compile_definitions(HAS_KDE6)
      set(default_nano_user nano_user_kde6)
      set(default_innate_ui innate_ui_kde6)
   endif()
   if(${PLASMA_RELEASE_MAJOR} EQUAL "5")
      set(PLASMA_RELEASE_MAJOR "5")
      set(HAS_KDE6 FALSE)
      set(HAS_KDE5 TRUE)
      set(HAS_Q6 FALSE)
      set(HAS_Q5 TRUE)
      add_compile_definitions(HAS_KDE5)
      set(default_nano_user nano_user_kde5)
      set(default_innate_ui innate_ui_kde5)
   endif()
   message(STATUS "HAS_KDE6 is ${HAS_KDE6}")
   message(STATUS "HAS_KDE5 is ${HAS_KDE5}")
endif()



