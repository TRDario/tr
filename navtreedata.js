/*
 @licstart  The following is the entire license notice for the JavaScript code in this file.

 The MIT License (MIT)

 Copyright (C) 1997-2020 by Dimitri van Heesch

 Permission is hereby granted, free of charge, to any person obtaining a copy of this software
 and associated documentation files (the "Software"), to deal in the Software without restriction,
 including without limitation the rights to use, copy, modify, merge, publish, distribute,
 sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all copies or
 substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING
 BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

 @licend  The above is the entire license notice for the JavaScript code in this file
*/
var NAVTREE =
[
  [ "tr", "index.html", [
    [ "Configuration and Building", "md_pages_2building.html", [
      [ "Tooling", "md_pages_2building.html#autotoc_md1", null ],
      [ "Modules", "md_pages_2building.html#autotoc_md2", [
        [ "Utility module", "md_pages_2building.html#autotoc_md3", null ],
        [ "Audio module", "md_pages_2building.html#autotoc_md4", null ],
        [ "System and graphics module", "md_pages_2building.html#autotoc_md5", null ],
        [ "ImGui integration module", "md_pages_2building.html#autotoc_md6", null ],
        [ "Tests", "md_pages_2building.html#autotoc_md7", null ]
      ] ],
      [ "Compile definitions", "md_pages_2building.html#autotoc_md8", null ],
      [ "Documentation", "md_pages_2building.html#autotoc_md9", null ]
    ] ],
    [ "CMake Library", "md_pages_2cmake.html", [
      [ "Definitions", "md_pages_2cmake.html#autotoc_md11", [
        [ "<span class=\"tt\">TR_HAS_GCC</span>, <span class=\"tt\">TR_HAS_CLANG</span>, <span class=\"tt\">TR_HAS_CLANG_CL</span>, <span class=\"tt\">TR_HAS_MSVC</span>", "md_pages_2cmake.html#autotoc_md12", null ],
        [ "<span class=\"tt\">TR_DO_NOTHING</span>", "md_pages_2cmake.html#autotoc_md13", null ]
      ] ],
      [ "Functions", "md_pages_2cmake.html#autotoc_md14", [
        [ "<span class=\"tt\">tr_generate_embeddable_string(TARGET, INPUT_FILE, OUTPUT_FILE, VARIABLE_NAME)</span>", "md_pages_2cmake.html#autotoc_md15", null ],
        [ "<span class=\"tt\">tr_generate_embeddable_binary(TARGET, INPUT_FILE, OUTPUT_FILE, VARIABLE_NAME)</span>", "md_pages_2cmake.html#autotoc_md16", null ],
        [ "<span class=\"tt\">tr_git_hash_setup()</span>", "md_pages_2cmake.html#autotoc_md17", null ],
        [ "<span class=\"tt\">tr_target_template(TARGET)</span>", "md_pages_2cmake.html#autotoc_md18", null ]
      ] ]
    ] ],
    [ "LLDB Formatters", "md_pages_2lldb.html", null ],
    [ "Topics", "topics.html", "topics" ],
    [ "Namespaces", "namespaces.html", [
      [ "Namespace List", "namespaces.html", "namespaces_dup" ],
      [ "Namespace Members", "namespacemembers.html", [
        [ "All", "namespacemembers.html", "namespacemembers_dup" ],
        [ "Functions", "namespacemembers_func.html", "namespacemembers_func" ],
        [ "Variables", "namespacemembers_vars.html", null ],
        [ "Typedefs", "namespacemembers_type.html", null ],
        [ "Enumerations", "namespacemembers_enum.html", null ]
      ] ]
    ] ],
    [ "Concepts", "concepts.html", "concepts" ],
    [ "Classes", "annotated.html", [
      [ "Class List", "annotated.html", "annotated_dup" ],
      [ "Class Index", "classes.html", null ],
      [ "Class Hierarchy", "hierarchy.html", "hierarchy" ],
      [ "Class Members", "functions.html", [
        [ "All", "functions.html", "functions_dup" ],
        [ "Functions", "functions_func.html", "functions_func" ],
        [ "Variables", "functions_vars.html", null ],
        [ "Typedefs", "functions_type.html", null ],
        [ "Enumerations", "functions_enum.html", null ],
        [ "Related Symbols", "functions_rela.html", null ]
      ] ]
    ] ],
    [ "Files", "files.html", [
      [ "File List", "files.html", "files_dup" ],
      [ "File Members", "globals.html", [
        [ "All", "globals.html", null ],
        [ "Macros", "globals_defs.html", null ]
      ] ]
    ] ]
  ] ]
];

var NAVTREEINDEX =
[
"alignment_8hpp.html",
"classtr_1_1audio__source.html#a1370efd5b4072c87084dd987f74f1ecb",
"classtr_1_1basic__zstring__view__zspan.html#a5b4380363010a4d19ba70cb85bd02f17",
"classtr_1_1file__binary__source.html#aed6abf5683dc370625c56860ca1d8c82",
"classtr_1_1inplace__vector.html#aed1602b2ac71a7622c683ccc69217526",
"classtr_1_1shader.html#acccb075cdc625ed4371ef0794abc1818",
"classtr_1_1unique__handle.html#a9873ae54682d6d3e60350d4e65734f36",
"functions_b.html",
"group__hash__map.html#ga1098181b4002211010878c6b66dccab3",
"group__math.html#gac2f5d86d70e5feb75ebfa7b50223081f",
"keyboard_8hpp_source.html",
"namespacetr_1_1literals_1_1angle__literals.html#a3db8f9ff004ac5cca1f20bc099a79796",
"structstd_1_1formatter_3_01tr_1_1localization__script__error_01_4.html#a71ccc49e30ea1ca5f861c80a147c1397",
"structtr_1_1localization__script__expected__equals__or__opening__brace.html#a6c6894a7f8cbef016dc33df588d7befa"
];

const SYNCONMSG = 'click to disable panel synchronization';
const SYNCOFFMSG = 'click to enable panel synchronization';
const LISTOFALLMEMBERS = 'List of all members';