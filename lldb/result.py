# LLDB formatter script for `tr::result`.

import lldb
from variant import TrVariantSyntheticProvider, _active_alternative, _alternative_summary, _is_empty_alternative

def _type_name(type: lldb.SBType) -> str:
	canonical_type = type.GetCanonicalType()
	name = canonical_type.GetName() if canonical_type.IsValid() else type.GetName()
	return "".join(name.split())

def _template_argument_names(type_name: str) -> list[str]:
	opening = type_name.find("<")
	if opening < 0:
		return []

	arguments = []
	depth = 0
	start = opening + 1
	for index in range(start, len(type_name)):
		character = type_name[index]
		if character == "<":
			depth += 1
		elif character == ">":
			if depth == 0:
				arguments.append(type_name[start:index].strip())
				return arguments
			depth -= 1
		elif character == "," and depth == 0:
			arguments.append(type_name[start:index].strip())
			start = index + 1
	return arguments

def _result_class(valobj: lldb.SBValue, alternative: lldb.SBValue) -> str:
	result_type = valobj.GetType()
	alternative_type_name = _type_name(alternative.GetType())
	for pack_index, class_ in ((0, "value"), (1, "error")):
		if pack_index >= result_type.GetNumberOfTemplateArguments():
			continue
		pack = result_type.GetTemplateArgumentType(pack_index)
		for type_name in _template_argument_names(pack.GetName()):
			if "".join(type_name.split()) == alternative_type_name:
				return class_
	return "unknown"

def _result_summary(valobj: lldb.SBValue, optional: bool = False) -> str:
	alternative = _active_alternative(valobj)
	if optional and _is_empty_alternative(alternative):
		return "<empty>"
	if alternative is None or not alternative.IsValid():
		return "<valueless>"
	class_ = _result_class(valobj, alternative)
	return f"({class_} - {alternative.GetTypeName()}) {_alternative_summary(alternative)}"

def tr_result_summary(valobj: lldb.SBValue, _) -> str:
	return _result_summary(valobj)

def __lldb_init_module(debugger, _):
	debugger.HandleCommand('type summary add -w tr --regex --python-function result.tr_result_summary "^tr::result<.+>$"')
	debugger.HandleCommand('type synthetic add -w tr --regex --python-class result.TrVariantSyntheticProvider "^tr::result<.+>$"')