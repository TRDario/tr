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
"classtr_1_1audio__stream.html#a513ff296cf480d3afc49f98df87a3f58",
"classtr_1_1defer.html#a70bec5d21322110dfb48548ed5cdca6b",
"classtr_1_1graphics__context.html#a7d04292e2daa9fec11774a9c6fffba90",
"classtr_1_1pixel__proxy.html#a6f0d0d97ffb7eab27ceceda25faceb71",
"classtr_1_1texture.html#aa2f61dba6b31ac9f5a231aa1c72580e8",
"classtr_1_1window__view.html#a226cb9947b741dd59488601423ab3315",
"group__audio__source.html#gga63890f33eb09fdb1b2daceab30525c01a7d793037a0760186574b0282f2f435e7",
"group__keyboard.html#gga2486b4522ec6a5959377cec072e5f33da415290769594460e2e485922904f345d",
"group__rgba.html#gaa44acaaaa2deb912380e7de9e75198d7",
"namespacetr_1_1ImGui.html#ab67962fb9e55074d23dfa6bbc9d36a98",
"namespacetr_1_1literals_1_1integer__literals.html#acc5d89120ebddb8f0a9f382a35ef58a1",
"structtr_1_1binary__reader_3_01boost_1_1unordered__node__set_3_01Key_01_4_01_4.html",
"structtr_1_1rgba.html#abc0c5c08ea9c1c192a16ba77ef9c713c"
];

const SYNCONMSG = 'click to disable panel synchronization';
const SYNCOFFMSG = 'click to enable panel synchronization';
const LISTOFALLMEMBERS = 'List of all members';