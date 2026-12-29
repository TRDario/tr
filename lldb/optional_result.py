# LLDB formatter script for `tr::optional_result`.

import lldb
from optional_variant import TrOptionalVariantSyntheticProvider
from result import _result_summary

def tr_optional_result_summary(valobj: lldb.SBValue, _) -> str:
	return _result_summary(valobj, optional=True)

def __lldb_init_module(debugger, _):
	debugger.HandleCommand('type summary add -w tr --regex --python-function optional_result.tr_optional_result_summary "^tr::optional_result<.+>$"')
	debugger.HandleCommand('type synthetic add -w tr --regex --python-class optional_result.TrOptionalVariantSyntheticProvider "^tr::optional_result<.+>$"')