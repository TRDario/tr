/// @file
/// @brief Tests utility/inplace_vector.hpp.

#include <gtest/gtest.h>
#include <tr/utility/inplace_vector.hpp>

//

namespace
{
	/// @brief Tracked integer value.
	struct tracked_int
	{
		/// @brief Number of constructed tracked integers.
		inline static int constructed{0};

		/// @brief Number of copied tracked integers.
		inline static int copy_constructed{0};

		/// @brief Number of move-constructed tracked integers.
		inline static int move_constructed{0};

		/// @brief Number of destroyed tracked integers.
		inline static int destroyed{0};

		//

		/// @brief Resets the tracked counts.
		static void reset_counts() noexcept
		{
			constructed = 0;
			copy_constructed = 0;
			move_constructed = 0;
			destroyed = 0;
		}

		//

		/// @brief Base integer.
		int value;

		//

		/// @brief Constructs a tracked integer.
		/// @param value Value of the tracker integer.
		[[nodiscard]] tracked_int(int value = 0) noexcept
			: value{value}
		{
			++constructed;
		}

		/// @brief Copied a tracked integer.
		/// @param copy Value to copy.
		[[nodiscard]] tracked_int(const tracked_int& copy) noexcept
			: value{copy.value}
		{
			++copy_constructed;
		}

		/// @brief Moves a tracked integer.
		/// @param move Value to move.
		[[nodiscard]] tracked_int(tracked_int&& move) noexcept
			: value{move.value}
		{
			++move_constructed;
		}

		/// @brief Destroys a tracked integer.
		~tracked_int() noexcept
		{
			++destroyed;
		}

		//

		/// @brief Copies a tracked integer.
		/// @param copy Value to copy.
		/// @return Reference to `*this`.
		tracked_int& operator=(const tracked_int& copy) = default;

		/// @brief Moves a tracked integer.
		/// @param move Value to move.
		/// @return Reference to `*this`.
		tracked_int& operator=(tracked_int&& move) = default;

		//

		/// @brief Compares two tracked integers for equality.
		/// @param lhs, rhs Tracked integers to compare.
		/// @return `true` if the integers are equal, `false` otherwise.
		[[nodiscard]] friend bool operator==(const tracked_int& lhs, const tracked_int& rhs) noexcept = default;

		/// @brief Compares a tracked integer with an integer for equality.
		/// @param lhs, rhs Integer to compare.
		/// @return `true` if the integers are equal, `false` otherwise.
		[[nodiscard, maybe_unused]] friend bool operator==(const tracked_int& lhs, int rhs) noexcept
		{
			return lhs.value == rhs;
		}
	};
} // namespace

//

/// @brief Tests whether a default-constructed inplace vector is empty.
TEST(InplaceVectorTest, DefaultConstructsEmpty)
{
	tracked_int::reset_counts();
	const tr::inplace_vector<tracked_int, 256> vector;
	EXPECT_TRUE(vector.empty());
	EXPECT_EQ(vector.size(), 0);
	EXPECT_EQ(vector.max_size(), 256);
	EXPECT_EQ(tracked_int::constructed, 0);
}

/// @brief Tests whether an inplace vector constructed with an initial size default-constructs elements.
TEST(InplaceVectorTest, SizedConstructorDefaultConstructsElements)
{
	tracked_int::reset_counts();
	const tr::inplace_vector<tracked_int, 256> vector(3);
	EXPECT_FALSE(vector.empty());
	ASSERT_EQ(vector.size(), 3);
	EXPECT_EQ(vector.max_size(), 256);
	EXPECT_EQ(tracked_int::constructed, 3);
	EXPECT_EQ(vector[0], 0);
	EXPECT_EQ(vector[1], 0);
	EXPECT_EQ(vector[2], 0);
}

/// @brief Tests whether an inplace vector constructed with an initial size and value copy-constructs elements.
TEST(InplaceVectorTest, FillConstructorCopiesElements)
{
	tracked_int::reset_counts();
	const tr::inplace_vector<tracked_int, 256> vector(3, 5);
	EXPECT_FALSE(vector.empty());
	ASSERT_EQ(vector.size(), 3);
	EXPECT_EQ(vector.max_size(), 256);
	EXPECT_EQ(tracked_int::copy_constructed, 3);
	EXPECT_EQ(vector[0], 5);
	EXPECT_EQ(vector[1], 5);
	EXPECT_EQ(vector[2], 5);
}

/// @brief Tests whether an inplace vector constructed from an iterator pair copies elements from it.
TEST(InplaceVectorTest, IteratorPairConstructorCopiesElements)
{
	std::array<tracked_int, 5> source{1, 2, 3, 4, 5};
	tracked_int::reset_counts();

	const tr::inplace_vector<tracked_int, 256> copied{source.begin() + 1, source.end() - 1};
	EXPECT_EQ(tracked_int::constructed, 0);
	EXPECT_EQ(tracked_int::copy_constructed, 3);
	EXPECT_EQ(tracked_int::move_constructed, 0);
	ASSERT_EQ(copied.size(), 3);
	EXPECT_EQ(copied[0], 2);
	EXPECT_EQ(copied[1], 3);
	EXPECT_EQ(copied[2], 4);

	const tr::inplace_vector<tracked_int, 256> moved{std::make_move_iterator(source.begin() + 2), std::make_move_iterator(source.end())};
	EXPECT_EQ(tracked_int::constructed, 0);
	EXPECT_EQ(tracked_int::copy_constructed, 3);
	EXPECT_EQ(tracked_int::move_constructed, 3);
	ASSERT_EQ(moved.size(), 3);
	EXPECT_EQ(moved[0], 3);
	EXPECT_EQ(moved[1], 4);
	EXPECT_EQ(moved[2], 5);
}

/// @brief Tests whether an inplace vector constructed from a range copies elements from it.
TEST(InplaceVectorTest, RangeConstructorCopiesElements)
{
	std::array<tracked_int, 5> source{1, 2, 3, 4, 5};
	tracked_int::reset_counts();

	const tr::inplace_vector<tracked_int, 256> vector{source};
	EXPECT_EQ(tracked_int::constructed, 0);
	EXPECT_EQ(tracked_int::copy_constructed, 5);
	EXPECT_EQ(tracked_int::move_constructed, 0);
	ASSERT_EQ(vector.size(), 5);
	EXPECT_EQ(vector[0], 1);
	EXPECT_EQ(vector[1], 2);
	EXPECT_EQ(vector[2], 3);
	EXPECT_EQ(vector[3], 4);
	EXPECT_EQ(vector[4], 5);
}

/// @brief Tests whether an inplace vector constructed from an initializer list copies elements from it.
TEST(InplaceVectorTest, InitializerListConstructorCopiesElements)
{
	const tr::inplace_vector<tracked_int, 256> vector{1, 2, 3};
	ASSERT_EQ(vector.size(), 3);
	EXPECT_EQ(vector[0], 1);
	EXPECT_EQ(vector[1], 2);
	EXPECT_EQ(vector[2], 3);
}

/// @brief Tests whether a copy-constructed inplace vector copies elements.
TEST(InplaceVectorTest, CopyConstructorCopiesElements)
{
	const tr::inplace_vector<tracked_int, 256> original{1, 2, 3, 4, 5};
	tracked_int::reset_counts();

	const tr::inplace_vector<tracked_int, 256> copy{original};
	EXPECT_EQ(tracked_int::constructed, 0);
	EXPECT_EQ(tracked_int::copy_constructed, 5);
	EXPECT_EQ(tracked_int::move_constructed, 0);
	ASSERT_EQ(copy.size(), 5);
	EXPECT_EQ(copy[0], 1);
	EXPECT_EQ(copy[1], 2);
	EXPECT_EQ(copy[2], 3);
	EXPECT_EQ(copy[3], 4);
	EXPECT_EQ(copy[4], 5);
}

/// @brief Tests whether a move-constructed inplace vector moves elements.
TEST(InplaceVectorTest, MoveConstructorMovesElements)
{
	tr::inplace_vector<tracked_int, 256> original{1, 2, 3, 4, 5};
	tracked_int::reset_counts();

	const tr::inplace_vector<tracked_int, 256> copy{std::move(original)};
	EXPECT_EQ(tracked_int::constructed, 0);
	EXPECT_EQ(tracked_int::copy_constructed, 0);
	EXPECT_EQ(tracked_int::move_constructed, 5);
	ASSERT_EQ(copy.size(), 5);
	EXPECT_EQ(copy[0], 1);
	EXPECT_EQ(copy[1], 2);
	EXPECT_EQ(copy[2], 3);
	EXPECT_EQ(copy[3], 4);
	EXPECT_EQ(copy[4], 5);
}

/// @brief Tests whether an inplace vector destructor destroys its elements.
TEST(InplaceVectorTest, DestructorDestroysElements)
{
	tracked_int::reset_counts();
	{
		tr::inplace_vector<tracked_int, 256> vector;
		vector.emplace_back(1);
		vector.emplace_back(2);
		vector.emplace_back(3);
		vector.emplace_back(4);
		vector.emplace_back(5);
		EXPECT_EQ(tracked_int::constructed, 5);
		EXPECT_EQ(tracked_int::destroyed, 0);
	}
	EXPECT_EQ(tracked_int::destroyed, 5);
}

/// @brief Tests accessing an inplace vector.
TEST(InplaceVectorTest, ProvidesAccess)
{
	tr::inplace_vector<int, 256> vector{1, 2, 3, 4, 5};
	const tr::inplace_vector<int, 256> cvector{1, 2, 3, 4, 5};
	EXPECT_EQ(vector[0], 1);
	EXPECT_EQ(cvector[0], 1);
	EXPECT_EQ(vector.at(2), 3);
	EXPECT_EQ(cvector.at(2), 3);
	EXPECT_EQ(vector.front(), 1);
	EXPECT_EQ(cvector.front(), 1);
	EXPECT_EQ(vector.back(), 5);
	EXPECT_EQ(cvector.back(), 5);
	EXPECT_EQ(*vector.data(), 1);
	EXPECT_EQ(*cvector.data(), 1);

	vector.front() = 10;
	vector.back() = 50;
	EXPECT_EQ(vector[0], 10);
	EXPECT_EQ(vector[4], 50);
}

/// @brief Tests an inplace vector as a range.
TEST(InplaceVectorTest, ModelsRange)
{
	tr::inplace_vector<int, 256> vector{1, 2, 3, 4, 5};
	const tr::inplace_vector<int, 256> cvector{1, 2, 3, 4, 5};
	EXPECT_EQ(*vector.begin(), 1);
	EXPECT_EQ(*vector.cbegin(), 1);
	EXPECT_EQ(*cvector.begin(), 1);
	EXPECT_EQ(*vector.rbegin(), 5);
	EXPECT_EQ(*vector.crbegin(), 5);
	EXPECT_EQ(*cvector.rbegin(), 5);

	const int sum{std::accumulate(vector.begin(), vector.end(), 0)};
	const int csum{std::accumulate(vector.begin(), vector.end(), 0)};
	EXPECT_EQ(sum, 15);
	EXPECT_EQ(csum, 15);

	for (int& v : vector) {
		v *= 10;
	}
	EXPECT_EQ(vector.front(), 10);
	EXPECT_EQ(vector.back(), 50);

	constexpr std::array<int, 5> comp{50, 40, 30, 20, 10};
	EXPECT_TRUE(std::ranges::equal(comp.begin(), comp.end(), vector.rbegin(), vector.rend()));
	EXPECT_TRUE(std::ranges::equal(comp.begin(), comp.end(), vector.crbegin(), vector.crend()));
}

/// @brief Tests inserting into an inplace vector.
TEST(InplaceVectorTest, Inserts)
{
	const std::array<tracked_int, 5> source{1, 2, 3, 4, 5};
	const std::array<tracked_int, 6> comp1{2, 1, 2, 3, 4, 5};
	const std::array<tracked_int, 7> comp2{6, 2, 1, 2, 3, 4, 5};
	const std::array<tracked_int, 10> comp3{6, 2, 1, 2, 3, 1, 2, 3, 4, 5};
	const std::array<tracked_int, 15> comp4{6, 2, 1, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5};
	const std::array<tracked_int, 18> comp5{6, 2, 1, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8};
	const std::array<tracked_int, 19> comp6{6, 2, 1, 7, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8};
	const std::array<tracked_int, 20> comp7{6, 2, 1, 7, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8, 1};
	const std::array<tracked_int, 21> comp8{6, 2, 1, 7, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8, 1, 2};
	const std::array<tracked_int, 22> comp9{6, 2, 1, 7, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8, 1, 2, 3};
	const std::array<tracked_int, 24> comp10{6, 2, 1, 7, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8, 1, 2, 3, 4, 5};
	const std::array<tracked_int, 29> comp11{6, 2, 1, 7, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5};
	const std::array<tracked_int, 31> comp12{6, 2, 1, 7, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 5, 10, 9, 8, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 6, 7};

	tr::inplace_vector<tracked_int, 256> vector{1, 2, 3, 4, 5};
	vector.insert(vector.begin(), source[1]);
	EXPECT_EQ(vector.size(), 6);
	EXPECT_TRUE(std::ranges::equal(vector, comp1));
	for (auto& v : vector) {
		std::cout << v.value << "\n";
	}

	vector.insert(vector.begin(), tracked_int{6});
	EXPECT_EQ(vector.size(), 7);
	EXPECT_TRUE(std::ranges::equal(vector, comp2));

	vector.insert(vector.begin() + 2, source.begin(), source.begin() + 3);
	EXPECT_EQ(vector.size(), 10);
	EXPECT_TRUE(std::ranges::equal(vector, comp3));

	vector.insert(vector.end() - 1, source);
	EXPECT_EQ(vector.size(), 15);
	EXPECT_TRUE(std::ranges::equal(vector, comp4));

	vector.insert(vector.end(), {10, 9, 8});
	EXPECT_EQ(vector.size(), 18);
	EXPECT_TRUE(std::ranges::equal(vector, comp5));

	vector.emplace(vector.begin() + 3, 7);
	EXPECT_EQ(vector.size(), 19);
	EXPECT_TRUE(std::ranges::equal(vector, comp6));

	vector.push_back(source[0]);
	EXPECT_EQ(vector.size(), 20);
	EXPECT_TRUE(std::ranges::equal(vector, comp7));

	vector.push_back(tracked_int{2});
	EXPECT_EQ(vector.size(), 21);
	EXPECT_TRUE(std::ranges::equal(vector, comp8));

	vector.emplace_back(3);
	EXPECT_EQ(vector.size(), 22);
	EXPECT_TRUE(std::ranges::equal(vector, comp9));

	vector.append(source.begin() + 3, source.end());
	EXPECT_EQ(vector.size(), 24);
	EXPECT_TRUE(std::ranges::equal(vector, comp10));

	vector.append(source);
	EXPECT_EQ(vector.size(), 29);
	EXPECT_TRUE(std::ranges::equal(vector, comp11));

	vector.append({6, 7});
	EXPECT_EQ(vector.size(), 31);
	EXPECT_TRUE(std::ranges::equal(vector, comp12));
}

/// @brief Tests erasing from an inplace vector.
TEST(InplaceVectorTest, Erases)
{
	tr::inplace_vector<tracked_int, 256> vector{1, 2, 3, 4, 5};
	const std::array<tracked_int, 4> comp1{1, 2, 4, 5};
	const std::array<tracked_int, 2> comp2{4, 5};
	tracked_int::reset_counts();

	vector.erase(vector.begin() + 2);
	EXPECT_EQ(tracked_int::destroyed, 1);
	EXPECT_EQ(vector.size(), 4);
	EXPECT_TRUE(std::ranges::equal(vector, comp1));

	vector.erase(vector.begin(), vector.begin() + 2);
	EXPECT_EQ(tracked_int::destroyed, 3);
	EXPECT_EQ(vector.size(), 2);
	EXPECT_TRUE(std::ranges::equal(vector, comp2));

	vector.pop_back();
	EXPECT_EQ(tracked_int::destroyed, 4);
	EXPECT_EQ(vector.size(), 1);
	EXPECT_EQ(vector.front(), 4);

	vector.clear();
	EXPECT_EQ(tracked_int::destroyed, 5);
	EXPECT_TRUE(vector.empty());
	EXPECT_EQ(vector.size(), 0);
}

/// @brief Tests resizing an inplace vector.
TEST(InplaceVectorTest, Resizes)
{
	const tracked_int copy{1};
	tr::inplace_vector<tracked_int, 256> vector;
	tracked_int::reset_counts();

	vector.resize(5);
	EXPECT_EQ(tracked_int::constructed, 5);
	EXPECT_EQ(vector.size(), 5);
	for (const tracked_int& v : vector) {
		EXPECT_EQ(v, 0);
	}

	vector.resize(10, copy);
	EXPECT_EQ(tracked_int::copy_constructed, 5);
	ASSERT_EQ(vector.size(), 10);
	EXPECT_EQ(vector[4], 0);
	EXPECT_EQ(vector[5], 1);

	vector.resize(3);
	EXPECT_EQ(tracked_int::destroyed, 7);
	EXPECT_EQ(vector.size(), 3);
}

/// @brief Tests whether an inplace vector correctly handles the lifetimes of its elements.
TEST(InplaceVectorTest, CorrectlyHandlesElementLifetimes)
{
	tracked_int::reset_counts();
	{
		tr::inplace_vector<tracked_int, 256> vector{};
		vector.emplace_back(1);
		vector.emplace(vector.begin(), 1);
		vector.insert(vector.begin() + 1, {1, 2, 3});
		vector.emplace(vector.begin() + 1, 4);
		vector.insert(vector.begin(), {1, 2});
		vector.erase(vector.begin() + 2);
		vector.pop_back();
	}
	EXPECT_EQ(tracked_int::constructed + tracked_int::copy_constructed + tracked_int::move_constructed, tracked_int::destroyed);
}

/// @brief Tests roundtripping an inplace vector through binary IO.
TEST(InplaceVectorTest, BinaryIoRoundtrips)
{
	tr::vector_binary_sink sink;
	const tr::inplace_vector<int, 5> original{1, 2, 3, 4};
	tr::write_binary(sink, original);

	tr::span_binary_source source{sink.vector()};
	tr::inplace_vector<int, 5> copy;
	tr::read_binary(source, copy);
	EXPECT_TRUE(std::ranges::equal(original, copy));
}