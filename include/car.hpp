#pragma once

#include "abstract_vehicle.hpp"
#include "vehicle_factory.hpp"
#include "vehicle_identifier.hpp"

namespace vhs
{
	class car : public abstract_vehicle, public vehicle_identifier
	{
	public:
		inline static size_t id = identify<car_factory>();
		car()
			: abstract_vehicle(200, 4, L"Автомобиль")
		{
			m_properties.push_back({ L"Максимальное количество пассажиров", 4 });
		}
	};
	class car_factory : public vehicle_factory
	{
	public:
		std::unique_ptr<abstract_vehicle> create() const override
		{
			return std::make_unique<car>();
		}
		size_t vehicle_id() const override
		{
			return car::id;
		}
	};
} // namespace vhs
