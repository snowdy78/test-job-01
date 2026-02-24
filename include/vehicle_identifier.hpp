#pragma once

#include "vehicle_manager.hpp"

namespace vhs
{
	/**
	 * @brief класс, управляющий генерацией уникальных id (в рамках данной реализации)
	 */
	class identifier_type
	{
		size_t counter = 0;

	public:
		/**
		 * @brief получение значения идентификатора
		 *
		 * @return size_t
		 */
		size_t get() const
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
		inline static identifier_type identifier;

	protected:
		template<class Fac>
		static size_t identify()
		{
			size_t id = identifier.get();
			identifier.update();
			return vehicle_manager::instance().push_back(id, std::make_unique<Fac>());
		}
	};
} // namespace vhs
