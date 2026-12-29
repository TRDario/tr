# LLDB formatter script for `tr::optional_variant`.

import lldb
from variant import TrVariantSyntheticProvider, tr_optional_variant_summary

class TrOptionalVariantSyntheticProvider(TrVariantSyntheticProvider):
	hide_empty = True

def __lldb_init_module(debugger, _):
	debugger.HandleCommand('type summary add -w tr --regex --python-function optional_variant.tr_optional_variant_summary "^tr::optional_variant<.+>$"')
	debugger.HandleCommand('type synthetic add -w tr --regex --python-class optional_variant.TrOptionalVariantSyntheticProvider "^tr::optional_variant<.+>$"')