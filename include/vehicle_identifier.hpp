#pragma once

#include "vehicle_manager.hpp"

namespace vhs
{
	/**
	 * @brief класс, управляющий генерацией уникальных id (в рамках данной реализации)
	 */
	class identifier
	{
		size_t counter = 0;

	public:
		/**
		 * @brief получение значения идентификатора
		 *
		 * @return size_t
		 */
		const size_t &get() const
		{
			return counter;
		}
		/**
		 * @brief обновляет значение идентификатора
		 *
		 * @return size_t
		 */
		void update()
		{
			++counter;
		}
	};
	/**
	 * @brief класс, обеспечивающий идентификацию транспорта
	 */
	class vehicle_identifier
	{
	protected:
		template<class Fac>
		static const size_t &identify()
		{
			static identifier identifier;
			size_t id = identifier.get();
			identifier.update();
			return vehicle_manager::instance().push_back(id, std::make_unique<Fac>());
		}
	};
} // namespace vhs
