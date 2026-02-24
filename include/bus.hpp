#pragma once

#include "abstract_vehicle.hpp"
#include "vehicle_factory.hpp"
#include "vehicle_identifier.hpp"

namespace vhs
{
	class bus : public abstract_vehicle, public vehicle_identifier
	{
	public:
		inline static size_t id = identify<bus_factory>();
		bus()
			: abstract_vehicle(100, 6, L"Автобус")
		{
			m_properties.push_back({ L"Количество мест", 20 });
		}
	};
	class bus_factory : public vehicle_factory
	{
	public:
		std::unique_ptr<abstract_vehicle> create() const override
		{
			return std::make_unique<bus>();
		}
		size_t vehicle_id() const override
		{
			return bus::id;
		}
	};
} // namespace vhs
