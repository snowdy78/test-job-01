#pragma once
#include "vehiclestatsfwd.hpp"

namespace vhs
{
	/**
	 * @brief пространство имен единиц измерения
	 *
	 */
	namespace unit_types
	{
		using unit_type			   = wchar_t const *;
		constexpr char_type none[] = L"";
		constexpr char_type km_h[] = L"км/ч";
		constexpr char_type pcs[]  = L"шт.";
	} // namespace unit_types
} // namespace vhs
