#pragma once

#include <utility>
#include <concepts>
#include <cstddef>

template <typename... Ts>
struct all_unique;

template <typename FirstType, typename... OtherTypes>
struct all_unique<FirstType, OtherTypes...>
{
	static constexpr bool value = (!std::same_as<FirstType, OtherTypes> && ...)
									&& all_unique<OtherTypes...>::value;
};

template <>
struct all_unique<>
{
	static constexpr bool value = true;
};

template <typename... Ts>
constexpr bool all_unique_v = all_unique<Ts...>::value;

template <typename T>
constexpr bool is_type_set_v = false;

template <typename TypeSet, typename RemoveType, typename... Types>
struct type_set_remove_impl;

template <typename... Ts> requires all_unique_v<Ts...>
struct type_set
{
	static constexpr std::size_t size = sizeof...(Ts);

	static constexpr bool empty = false;

	template <typename SearchType>
	static constexpr bool contains = (std::same_as<SearchType, Ts> || ...);

	template <typename InsertType>
	using insert = type_set<Ts..., InsertType>;

	template <typename RemoveType>
	using remove = typename type_set_remove_impl<type_set<>, RemoveType, Ts...>::type;
};

template <>
struct type_set<>
{
	static constexpr std::size_t size = 0;

	static constexpr bool empty = true;

	template <typename SearchType>
	static constexpr bool contains = false;

	template <typename InsertType>
	using insert = type_set<InsertType>;
};

template <typename... Ts>
constexpr bool is_type_set_v<type_set<Ts...>> = true;

template <typename AccumulatedTypes, typename RemoveType, typename FirstType, typename... OtherTypes>
	requires is_type_set_v<AccumulatedTypes>
struct type_set_remove_impl<AccumulatedTypes, RemoveType, FirstType, OtherTypes...>
{
	using next = std::conditional_t<
		!std::same_as<RemoveType, FirstType>,
		typename AccumulatedTypes::template insert<FirstType>,
		AccumulatedTypes
	>;

	using type = typename type_set_remove_impl<next, RemoveType, OtherTypes...>::type;
};

template <typename AccumulatedTypes, typename RemoveType>
	requires is_type_set_v<AccumulatedTypes>
struct type_set_remove_impl<AccumulatedTypes, RemoveType>
{
	using type = AccumulatedTypes;
};