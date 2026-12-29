# LLDB formatter script for texture views.

import lldb

def tr_texture_view_summary(valobj: lldb.SBValue, _):
	empty = valobj.EvaluateExpression("empty()").GetValueAsUnsigned()
	if not empty:
		return f"texture={valobj.EvaluateExpression("gl_texture()").GetSummary()}"
	else:
		return f"<empty>"

def __lldb_init_module(debugger, _):
	debugger.HandleCommand('type summary add -w tr --python-function texture_view.tr_texture_view_summary tr::mutable_texture_view')
	debugger.HandleCommand('type summary add -w tr --python-function texture_view.tr_texture_view_summary tr::texture_view')