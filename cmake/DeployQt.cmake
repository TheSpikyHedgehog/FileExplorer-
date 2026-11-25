# Runs windeployqt on an executable as a post-build step.
# Called with: cmake -DWINDEPLOYQT=<path> -DEXE=<path> -P DeployQt.cmake
#
# windeployqt refuses executables that don't use Qt yet (e.g. a plain
# "hello world" main). That shouldn't break the build, so failures here
# only print a message.

execute_process(
    COMMAND "${WINDEPLOYQT}" --no-translations --verbose 0 "${EXE}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE output
)

if(NOT result EQUAL 0)
    string(STRIP "${output}" output)
    message(STATUS "Skipped copying Qt DLLs: ${output}")
endif()
