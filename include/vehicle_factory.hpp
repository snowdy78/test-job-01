#pragma once

#include <memory>
#include "abstract_vehicle.hpp"

namespace vhs
{
	/**
	 * @brief фабрика транспорта
	 *
	 */
	struct vehicle_factory
	{
	public:
		/**
		 * @brief фабричный метод
		 *
		 * @return std::unique_ptr<abstract_vehicle>
		 */
		virtual std::unique_ptr<abstract_vehicle> create() const = 0;
		/**
		 * @brief возвращает id транспорта
		 *
		 * @return size_t
		 */
		virtual size_t vehicle_id() const = 0;
	};
} // namespace vhs
