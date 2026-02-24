#pragma once
#include "vehicle_factory.hpp"

namespace vhs
{
	class vehicle_manager
	{
	public:
		using factory_pointer = std::unique_ptr<vehicle_factory>;
		using vehicle_pointer = std::unique_ptr<abstract_vehicle>;
		using value_type	  = factory_pointer;
		using key_type		  = size_t;
		using container_type  = std::vector<value_type>;

	private:
		/**
		 * @brief массив фабрик
		 */
		inline static container_type m_factories;
		friend class vehicle_identifier;
		vehicle_manager() = default;

	public:
		/**
		 * @brief возвращает ссылку на singleton объект
		 *
		 * @return vehicle_manager&
		 */
		static vehicle_manager &instance()
		{
			static vehicle_manager instance;
			return instance;
		}
		/**
		 * @brief возвращает количество уникальных фабрик
		 *
		 * @return size_t
		 */
		size_t factory_count() const
		{
			return m_factories.size();
		}
		/**
		 * @brief создает транспорт по его id
		 *
		 * @param id
		 * @return vehicle_pointer
		 */
		vehicle_pointer create(key_type id) const
		{
			return m_factories[id]->create();
		}

		auto begin() const
		{
			return m_factories.begin();
		}
		auto end() const
		{
			return m_factories.end();
		}

	private:
		/**
		 * @brief добавляет фабрику по id транспорта
		 *
		 * @param vehicle_id
		 * @param factory
		 * @return key_type
		 */
		const key_type &push_back(const key_type &vehicle_id, value_type &&factory)
		{
			m_factories.push_back(std::move(factory));
			return vehicle_id;
		}
	};
} // namespace vhs
