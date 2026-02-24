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
	class vehicle_factory;
	class identifier_type;
	class vehicle_identifier;
	class vehicle_manager;
	class abstract_vehicle;
	class car;
	class car_factory;
	class bus;
	class bus_factory;
	class motorcycle;
	class motorcycle_factory;
	class scooter;
	class scooter_factory;
} // namespace vhs
