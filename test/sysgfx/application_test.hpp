/// @file
/// @brief Provides a basic framework for running tests that require being run within a tr application.

#pragma once
#include <tr/sysgfx/application.hpp>
#include <tr/utility/zstring_view_zspan.hpp>

//

/// @brief tr application specialization for sysgfx tests.
class test_application final : public tr::application
{
  public:
	/// @brief Constructs a test application.
	/// @tparam Test function type.
	/// @param test Test to run.
	template <std::invocable Test>
	[[nodiscard]] test_application(Test&& test)
		: m_test{std::move(test)}
	{
	}

	/// @brief Runs the test function.
	/// @return `tr::signal::exit`.
	inline signal initialize(tr::zstring_view_zspan) override
	{
		m_test();
		return signal::exit;
	}

  private:
	/// @brief Test function.
	std::function<void()> m_test;
};

//

/// @brief Macro to create an application test.
#define TR_APPLICATION_TEST(test_suite_name, test_name)                                                                                    \
	void TR_JOIN(TR_JOIN(test_suite_name, _), test_name)();                                                                                \
	TEST(test_suite_name, test_name)                                                                                                       \
	{                                                                                                                                      \
		(void)tr::run_application<test_application>(0, 0, {}, TR_JOIN(TR_JOIN(test_suite_name, _), test_name));                            \
	}                                                                                                                                      \
	void TR_JOIN(TR_JOIN(test_suite_name, _), test_name)()
