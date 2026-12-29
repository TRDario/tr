# LLDB formatter script for `tr::variant`.

import lldb
import json

def _active_alternative(valobj: lldb.SBValue) -> lldb.SBValue | None:
	value = valobj.GetNonSyntheticValue()
	base = None
	for _ in range(16):
		if value.GetTypeName().startswith("std::variant<"):
			base = value.GetSyntheticValue()
			break
		if value.GetNumChildren() == 0:
			return None
		value = value.GetChildAtIndex(0).GetNonSyntheticValue()
	if base is None or not base.IsValid():
		return None
	if base.GetNumChildren() == 0:
		return None
	return base.GetChildAtIndex(0)

def _alternative_summary(alternative: lldb.SBValue) -> str:
	value = alternative.GetSummary()
	return value if value is not None else alternative.GetValue() or "<value>"

def _is_empty_alternative(alternative: lldb.SBValue | None) -> bool:
	return alternative is None or not alternative.IsValid() or alternative.GetTypeName() == "tr::empty_variant_t"

def tr_variant_summary(valobj: lldb.SBValue, _) -> str:
	alternative = _active_alternative(valobj)
	if alternative is None or not alternative.IsValid():
		return "<valueless>"

	return _alternative_summary(alternative)

def tr_optional_variant_summary(valobj: lldb.SBValue, _) -> str:
	alternative = _active_alternative(valobj)
	if _is_empty_alternative(alternative):
		return "<empty>"
	return _alternative_summary(alternative)

class TrVariantSyntheticProvider:
	hide_empty = False

	def __init__(self, valobj: lldb.SBValue, _):
		self.valobj = valobj
		self.update()

	def update(self) -> bool:
		self.alternative = _active_alternative(self.valobj)
		self.type_value = None
		if not self.hide_empty or not _is_empty_alternative(self.alternative):
			if self.alternative is not None and self.alternative.IsValid():
				self.type_value = self.valobj.GetFrame().EvaluateExpression(json.dumps(self.alternative.GetTypeName())).Clone("type")
		return True

	def has_children(self) -> bool:
		return self.type_value is not None and self.type_value.IsValid()

	def num_children(self, max_children: int) -> int:
		if self.type_value is None or not self.type_value.IsValid():
			return 0
		return min(1 + self.alternative.GetNumChildren(), max_children)

	def get_child_index(self, name: str) -> int:
		if self.type_value is None or not self.type_value.IsValid():
			return -1
		if name == "type":
			return 0
		for index in range(self.alternative.GetNumChildren()):
			if self.alternative.GetChildAtIndex(index).GetName() == name:
				return index + 1
		return -1

	def get_child_at_index(self, index: int) -> lldb.SBValue | None:
		if self.type_value is None or not self.type_value.IsValid():
			return None
		if index == 0:
			return self.type_value
		if 1 <= index <= self.alternative.GetNumChildren():
			return self.alternative.GetChildAtIndex(index - 1)
		return None

	def get_value(self) -> lldb.SBValue:
		return self.valobj

def __lldb_init_module(debugger, _):
	debugger.HandleCommand('type summary add -w tr --regex --python-function variant.tr_variant_summary "^tr::variant<.+>$"')
	debugger.HandleCommand('type synthetic add -w tr --regex --python-class variant.TrVariantSyntheticProvider "^tr::variant<.+>$"')