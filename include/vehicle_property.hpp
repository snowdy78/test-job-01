#pragma once
#include "vhsfwd.hpp"


namespace vhs
{
	/**
	 * @brief характеристика транспорта (строка таблицы характеристик)
	 */
	class vehicle_property
	{
		string_type m_name, m_unit_type, m_value;

	public:
		template<class T>
		vehicle_property(const string_type &name, const T &value, const string_type &unit_type = L"")
			: m_name(name),
			  m_unit_type(unit_type)
		{
			m_value = prepare_value(value);
		}
		/**
		 * @brief обновляет название характеристики
		 * @param name название
		 */
		void name(const string_type &name)
		{
			m_name = name;
		}
		/**
		 * @brief обновляет значение характеристики
		 * @param value значение
		 */
		template<class T>
		void value(const T &value)
		{
			m_value = prepare_value(value);
		}
		/**
		 * @brief обновляет единицу измерения характеристики
		 * @param unit_type единицу измерения
		 */
		void unit_type(const string_type &unit_type)
		{
			m_unit_type = unit_type;
		}
		/**
		 * @brief возвращает название характеристики
		 * @param unit_type название измерения
		 */
		string_type name() const
		{
			return m_name;
		}
		/**
		 * @brief возвращает значение характеристики
		 * @param unit_type значение измерения
		 */
		string_type value() const
		{
			return m_value;
		}
		/**
		 * @brief возвращает единицу измерения характеристики
		 * @param unit_type единицу измерения
		 */
		string_type unit_type() const
		{
			return m_unit_type;
		}

		/**
		 * @brief преобразует данные о характеристике в строковые данные
		 *
		 * @param value данные о характеристике
		 * @return string_type
		 */
		string_type to_string() const
		{
			return m_name + L": " + m_value + L" " + m_unit_type;
		}

	private:
		/**
		 * @brief проверяет может ли из значения получиться строка
		 *
		 * @tparam T
		 * @param value
		 * @return string_type
		 */
		template<class T>
		static string_type prepare_value(const T &value)
		{

			if constexpr (std::is_same_v<string_type, T>)
			{
				return value;
			}
			else if constexpr (std::is_same_v<string_type, std::wstring>)
			{
				return std::to_wstring(value);
			}
			else
			{
				return std::to_string(value);
			}

		}
	};
} // namespace vhs
