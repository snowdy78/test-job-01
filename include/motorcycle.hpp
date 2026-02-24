#pragma once

#include "abstract_vehicle.hpp"
#include "vehicle_factory.hpp"
#include "vehicle_identifier.hpp"

namespace vhs
{

	class motorcycle : public abstract_vehicle, public vehicle_identifier
	{
	public:
		inline static size_t id = identify<motorcycle_factory>();
		motorcycle()
			: abstract_vehicle(100, 2, L"Мотоцикл")
		{
			m_properties.push_back({ L"Максимальное количество пассажиров", 1 });
		}
	};

	class motorcycle_factory : public vehicle_factory
	{
	public:
		std::unique_ptr<abstract_vehicle> create() const override
		{
			return std::make_unique<motorcycle>();
		}
		size_t vehicle_id() const override
		{
			return motorcycle::id;
		}
	};
} // namespace vhs
