#pragma once
#include <vector>
#include "unit_types.hpp"
#include "vehicle_property.hpp"

namespace vhs
{

	/**
	 * @brief абстрактный класс транспортного средства
	 */
	class abstract_vehicle
	{
	public:
		using string_type				  = vhs::string_type;
		using properties_type			  = std::vector<vehicle_property>;
		using properties_iterator		  = properties_type::iterator;
		using properties_const_iterator	  = properties_type::const_iterator;
		using properties_reverse_iterator = properties_type::reverse_iterator;
		using properties_value_type		  = properties_type::value_type;

	protected:
		/**
		 * @brief таблица характеристик транспорта
		 */
		properties_type m_properties;

	public:
		/**
		 * @brief Construct a new vehicle object
		 *
		 * @param max_speed максимальная скорость
		 * @param wheel_count количество колес
		 * @param vehicle_type_name название типа транспорта (мотоцикл, автобус)
		 */
		abstract_vehicle(
			int max_speed = 0, size_t wheel_count = 0, const string_type &vehicle_name = L"Неизвестный тип транспорта"
		)
		{
			m_properties = {
				{ L"Наименование транспорта", vehicle_name },
				{ L"Максимальная скорость", max_speed, unit_types::km_h },
				{ L"Количество колес", wheel_count, unit_types::pcs },
			};
		}
		/**
		 * @brief Destroy the vehicle object
		 */
		virtual ~abstract_vehicle() = 0;
		const vehicle_property &get_property(size_t index) const
		{
			return m_properties[index];
		}
		/**
		 * @brief возвращает все характеристики транспорта
		 * @return float
		 */
		string_type stats() const
		{
			string_type stats;
			for (auto &property: m_properties)
			{
				stats += property.to_string() + L"\n";
			}
			return stats;
		}

	protected:
		properties_iterator properties_begin()
		{
			return m_properties.begin();
		}
		properties_iterator properties_end()
		{
			return m_properties.end();
		}
		properties_const_iterator properties_begin() const
		{
			return m_properties.begin();
		}
		properties_const_iterator properties_end() const
		{
			return m_properties.end();
		}
		properties_const_iterator properties_cbegin() const
		{
			return m_properties.cbegin();
		}
		properties_const_iterator properties_cend() const
		{
			return m_properties.cend();
		}
	};

	inline abstract_vehicle::~abstract_vehicle() = default;
} // namespace vhs
