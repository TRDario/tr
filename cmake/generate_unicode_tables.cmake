###########################################################################################################################################
##                                                                                                                                       ##
## Provides functions for generating Unicode table C++ headers.                                                                          ##
##                                                                                                                                       ##
###########################################################################################################################################

add_executable(generate_unicode_case_folding_table tools/generate_unicode_case_folding_table.c)

# Processes Unicode case folding pairs from <SOURCE DIR>/INPUT_FILE into an embeddable array named VARIABLE_NAME and outputs to <BINARY DIR>/include/generated/OUTPUT_FILE.
function(tr_impl_generate_unicode_case_folding_table TARGET SCOPE INPUT_FILE OUTPUT_FILE VARIABLE_NAME)
    set(RELATIVE_OUTPUT_PATH ${OUTPUT_FILE})
    cmake_path(ABSOLUTE_PATH INPUT_FILE BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    cmake_path(ABSOLUTE_PATH OUTPUT_FILE BASE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/include/generated")

    add_custom_command(
        OUTPUT "${OUTPUT_FILE}"
        COMMAND $<TARGET_FILE:generate_unicode_case_folding_table> "${INPUT_FILE}" "${OUTPUT_FILE}" "${VARIABLE_NAME}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        DEPENDS generate_unicode_case_folding_table "${INPUT_FILE}"
        COMMENT "Generating embedded Unicode case folding table header ${RELATIVE_OUTPUT_PATH}"
        VERBATIM
    )
    target_sources(${TARGET} PRIVATE "${OUTPUT_FILE}")
    target_include_directories(${TARGET} ${SCOPE} ${CMAKE_CURRENT_BINARY_DIR}/include)
endfunction()