# LLDB formatter script for graphics objects.

import lldb

def tr_graphics_object_summary(valobj: lldb.SBValue, _):
	return f"label={valobj.EvaluateExpression("label()").GetSummary()}"

def tr_emptiable_graphics_object_summary(valobj: lldb.SBValue, _):
	empty = valobj.EvaluateExpression("empty()").GetValueAsUnsigned()
	if not empty:
		return f"label={valobj.EvaluateExpression("label()").GetSummary()}"
	else:
		return f"<empty>"

def __lldb_init_module(debugger, _):
	debugger.HandleCommand('type summary add -w tr --regex --python-function graphics_object.tr_graphics_object_summary "^tr::basic_graphics_buffer<.+>$"')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_emptiable_graphics_object_summary tr::compute_shader')
	debugger.HandleCommand('type summary add -w tr --regex --python-function graphics_object.tr_graphics_object_summary "^tr::dynamic_atlas<.+>$"')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_emptiable_graphics_object_summary tr::fragment_shader')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::framebuffer')
	debugger.HandleCommand('type summary add -w tr --regex --python-function graphics_object.tr_graphics_object_summary "^tr::graphics_array<.+>$"')
	debugger.HandleCommand('type summary add -w tr --regex --python-function graphics_object.tr_graphics_object_summary "^tr::graphics_buffer<.+>$"')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::graphics_buffer_view')
	debugger.HandleCommand('type summary add -w tr --regex --python-function graphics_object.tr_graphics_object_summary "^tr::graphics_vector<.+>$"')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::ping_pong_target')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_emptiable_graphics_object_summary tr::shader')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::shader_pipeline')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::sized_graphics_buffer_view')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::texture')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::texture_target')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_emptiable_graphics_object_summary tr::vertex_array')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_graphics_object_summary tr::vertex_buffer_view')
	debugger.HandleCommand('type summary add -w tr --python-function graphics_object.tr_emptiable_graphics_object_summary tr::vertex_shader')