#pragma once
#include "vhsfwd.hpp"

namespace vhs
{
	/**
	 * @brief пространство имен единиц измерения
	 *
	 */
	namespace unit_types
	{
		using unit_type			   = char_type const *;
		constexpr char_type none[] = {};
		constexpr char_type km_h[] = "км/ч";
		constexpr char_type pcs[]  = "шт.";
	} // namespace unit_types
} // namespace vhs
