#include <concepts>
#include "type_set.hpp"

int main()
{
	using TS = type_set<>::insert<float>::insert<char>::remove<char>;
	static_assert(std::same_as<TS, type_set<float>>, "x");
}