#pragma once

#include "abstract_vehicle.hpp"
#include "vehicle_factory.hpp"
#include "vehicle_identifier.hpp"

namespace vhs
{

	class scooter : public abstract_vehicle, public vehicle_identifier
	{
	public:
		inline static size_t id = identify<scooter_factory>();
		scooter()
			: abstract_vehicle(100, 2, L"Самокат")
		{}
	};

	class scooter_factory : public vehicle_factory
	{
	public:
		std::unique_ptr<abstract_vehicle> create() const override
		{
			return std::make_unique<scooter>();
		}
		size_t vehicle_id() const override
		{
			return scooter::id;
		}
	};
} // namespace vhs
