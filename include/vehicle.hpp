#pragma once
#include <utility>
#include <vector>
#include "unit_types.hpp"
#include "vehiclestatsfwd.hpp"

namespace vhs
{
	/**
	 * @brief абстрактный класс транспортного средства
	 */
	class vehicle
	{
	public:
		using string_type				  = vhs::string_type;
		using properties_key_type		  = string_type;
		using properties_mapped_type	  = string_type;
		using properties_type			  = std::vector<std::pair<properties_key_type, properties_mapped_type>>;
		using properties_iterator		  = properties_type::iterator;
		using properties_const_iterator	  = properties_type::const_iterator;
		using properties_reverse_iterator = properties_type::reverse_iterator;
		using properties_value_type		  = properties_type::value_type;
		/**
		 * @brief характеристика транспорта
		 *
		 * @tparam T тип значения характеристики
		 * @tparam UnitType единица измерения характеристики (по умолчанию - none)
		 */
		template<class T, unit_types::unit_type UnitType = unit_types::none>
		class property_type
		{
		public:
			/**
			 * @brief название характеристики
			 */
			string_type first;
			/**
			 * @brief значение характеристики
			 */
			T second;
			/**
			 * @brief Construct a new property type object
			 *
			 * @param name название характеристики
			 * @param value значение характеристики
			 */
			property_type(string_type const &name, const T &value)
				: first(name),
				  second(value)
			{}
			/**
			 * @brief возвращает единицу измерения
			 *
			 * @return string_type
			 */
			static unit_types::unit_type unit_type()
			{
				return UnitType;
			}
		};

	private:
		/**
		 * @brief наименование типа транспортного средства (например: автобус, мотоцикл)
		 */
		property_type<string_type> m_vehicle_type_name{ L"Наименование транспорта", L"" };
		/**
		 * @brief максимальная скорость транспорта
		 */
		property_type<float, unit_types::km_h> m_max_speed{ L"Максимальная скорость", 0 };
		/**
		 * @brief количество колес транспорта
		 * вероятно тип значения должен быть int8_t ?? (в угоду программной логики пусть будет количественный тип)
		 */
		property_type<size_t, unit_types::pcs> m_wheel_count{ L"Количество колес", 0 };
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
		vehicle(
			float max_speed = 0, size_t wheel_count = 0,
			const string_type &vehicle_type_name = L"Неизвестный тип транспорта"
		)
		{
			m_max_speed.second		   = max_speed;
			m_wheel_count.second	   = wheel_count;
			m_vehicle_type_name.second = vehicle_type_name;
			add_property(m_vehicle_type_name);
			add_property(m_max_speed);
			add_property(m_wheel_count);
		}
		/**
		 * @brief
		 *
		 */
		virtual ~vehicle() = 0;

		/**
		 * @brief возвращает максимальную скорость
		 * @return float
		 */
		float max_speed() const
		{
			return m_max_speed.second;
		}

		/**
		 * @brief возвращает количество колес
		 * @return float
		 */
		size_t wheel_count() const
		{
			return m_wheel_count.second;
		}

		/**
		 * @brief возвращает название типа транспорта
		 *
		 * @return string_type
		 */
		string_type vehicle_type_name() const
		{
			return m_vehicle_type_name.second;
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
				stats += property.first + L": " + property.second + L"\n";
			}
			return stats;
		}

	protected:
		/**
		 * @brief добавляет характеристику в таблицу характеристик транспорта
		 *
		 * @tparam T - тип значения характеристики
		 * @param property_name - название характеристики
		 * @param value - значение характеристики
		 */
		template<class T, class UnitType>
		void add_property(const string_type &property_name, const T &value, const UnitType &unit_type)
		{
			if constexpr (std::is_same_v<T, string_type>)
			{
				m_properties.push_back({ property_name, value });
			}
			else
			{
				m_properties.push_back({ property_name, std::to_wstring(value) + value.unit_type() });
			}
		}
		/**
		 * @brief добавляет характеристику в таблицу характеристик транспорта
		 *
		 * @tparam T - тип значения характеристики
		 * @param value - пара (std::pair): значение и название характеристики
		 */
		template<class T, unit_types::unit_type UnitType>
		void add_property(const property_type<T, UnitType> &value)
		{
			if constexpr (std::is_same_v<T, string_type>)
			{
				m_properties.push_back({ value.first, value.second });
			}
			else
			{
				m_properties.push_back({ value.first, std::to_wstring(value.second) + L" " + value.unit_type() });
			}
		}
		/**
		 * @brief добавляет характеристику в таблицу характеристик транспорта
		 *
		 * @param value - пара (std::pair): значение и название характеристики
		 */
		void add_property(properties_value_type &&value)
		{
			m_properties.push_back(std::move(value));
		}
		/**
		 * @brief вставляет характеристику в указанное место таблицы характеристик транспорта
		 *
		 * @param pos - место в таблице (позиция)
		 * @param value - пара (std::pair): значение и название характеристики
		 */
		void insert_property(properties_const_iterator pos, const properties_value_type &value)
		{
			m_properties.insert(pos, value);
		}
		/**
		 * @brief вставляет характеристику в указанное место таблицы характеристик транспорта
		 *
		 * @param pos - место в таблице (позиция)
		 * @param value - пара (std::pair): значение и название характеристики
		 */
		void insert_property(properties_const_iterator pos, properties_value_type &&value)
		{
			m_properties.insert(pos, std::move(value));
		}
		/**
		 * @brief удаляет характеристику из таблицы
		 *
		 * @param pos - позиция характеристики
		 */
		void remove_property(properties_const_iterator pos)
		{
			m_properties.erase(pos);
		}
	};

	inline vehicle::~vehicle() = default;
} // namespace vhs
