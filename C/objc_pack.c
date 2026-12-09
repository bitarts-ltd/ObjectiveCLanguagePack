/**
    @file objc_pack.c
    @author Warren Mann
    @copyright
    Copyright © 2026 BitArts, Ltd (warren@bitarts.us). MIT License: see LICENSE.
    @brief The Objective-C language pack, written in C.
    @details
    The port of ../Sources/ObjectiveCPack.swift to AemberLanguageKit's C
    pack ABI (aember_pack.h): Objective-C (.m) files, read with
    tree-sitter-objc (../Grammar/), whose highlights add to C's, as the
    language inherits C's queries. The C Family pack, which comes with
    Aember, runs clangd for them, and builds come from the build systems
    that already build Objective-C: Xcode projects (the Swift pack), CMake
    and Make (C Family). .mm files stay C++ in C Family, since no grammar
    reads Objective-C++ well.

    The code graph reads @interface as a class and @implementation as an
    extension of it, @protocol, methods by their selector's first part,
    properties by their declarator, blocks as anonymous functions, and
    #import and @import.

    Its query is ../Queries, turned into pack_data.h by the SDK's
    C/Scripts/pack-c-data.py (make data). Build it with the Makefile
    beside it.
*/

#include "aember_pack.h"
#include "pack_data.h"

#include <stddef.h>

const void *tree_sitter_objc(void);

// MARK: - Language

static const aember_symbol_rule_t symbols[] = {
    // Objective-C
    {"class_interface", AEMBER_SYMBOL_CLASS},
    {"class_implementation", AEMBER_SYMBOL_EXTENSION},
    {"protocol_declaration", AEMBER_SYMBOL_PROTOCOL},
    {"method_declaration", AEMBER_SYMBOL_METHOD},
    {"method_definition", AEMBER_SYMBOL_METHOD},
    {"struct_declarator", AEMBER_SYMBOL_PROPERTY},
    // C
    {"function_definition", AEMBER_SYMBOL_FUNCTION},
    {"struct_specifier", AEMBER_SYMBOL_STRUCT},
    {"enum_specifier", AEMBER_SYMBOL_ENUM},
    {"enumerator", AEMBER_SYMBOL_ENUM_CASE},
    {"field_declaration", AEMBER_SYMBOL_PROPERTY},
    {NULL, AEMBER_SYMBOL_OTHER},
};

// A method's first identifier child is its selector's first part; its
// return type comes before it
static const aember_pair_t name_child_types[] = {
    {"method_declaration", "identifier"},
    {"method_definition", "identifier"},
    {NULL, NULL},
};

static const aember_code_graph_t code_graph = {
    .symbols = symbols,
    .name_child_types = name_child_types,
    .imports = (const char *const[]){"preproc_include", "module_import", NULL},
    .anonymous_functions = (const char *const[]){"block_literal", NULL},
};

static const aember_language_t objc = {
    .id = "objc",
    .display_name = {"Objective-C", NULL},
    .extensions = (const char *const[]){"m", NULL},
    .lsp_language_id = "objective-c",
    .line_comment = "//",
    .block_comment_start = "/*",
    .block_comment_end = "*/",
    .doc_comment = "/**",
    .grammar = tree_sitter_objc,
    .grammar_abi = 14,
    .queries = {.highlights = pack_query_highlights},
    .inherits_queries_from = "c",
    .code_graph = &code_graph,
};

// MARK: - The Pack

static const aember_pair_t summary_translations[] = {
    {"de", "Objective-C-Dateien, mit clangd aus dem C-Family-Paket"},
    {"es", "Archivos de Objective-C, con clangd del paquete C Family"},
    {"fr", "Fichiers Objective-C, avec clangd du pack C Family"},
    {"it", "File Objective-C, con clangd dal pacchetto C Family"},
    {"ja", "Objective-C ファイル。clangd は C Family パックのものを使います"},
    {"ru", "Файлы Objective-C, с clangd из пакета C Family"},
    {NULL, NULL},
};

static const aember_language_t *const languages[] = {&objc, NULL};

static const aember_pack_t pack = {
    .abi_major = AEMBER_PACK_ABI_MAJOR,
    .abi_minor = AEMBER_PACK_ABI_MINOR,
    .id = "objective-c",
    .name = {"Objective-C", NULL},
    .version = "2.0.0",
    .summary = {"Objective-C files, with clangd from the C Family pack", summary_translations},
    .author = "BitArts",
    .homepage = "https://github.com/bitarts-ltd/ObjectiveCLanguagePack",
    .languages = languages,
};

AEMBER_PACK_EXPORT const aember_pack_t *aember_pack_entry(const aember_host_t *host) {
    (void)host;
    return &pack;
}
