#pragma once
#include <string>

/**
 * @brief пространство имен vhs (сокращенно VehicleStats)
 */
namespace vhs
{
	using string_type = std::wstring; // wide string для русского текста
	using char_type	  = wchar_t;
	class vehicle_property;
	class abstract_vehicle;
	class car;
	class bus;
	class motorcycle;
	class scooter;
} // namespace vhs
