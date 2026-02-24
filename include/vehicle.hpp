#include <map>
#include "vehiclestatsfwd.hpp"


namespace vehiclestats
{
	/**
	 * @brief абстрактный класс транспортного средства
	 */
	class vehicle
	{
	public:
		using string_type				  = vhs::string_type;
		using properties_type			  = std::map<string_type, string_type>;
		using properties_iterator		  = properties_type::iterator;
		using properties_const_iterator	  = properties_type::const_iterator;
		using properties_reverse_iterator = properties_type::reverse_iterator;
		using properties_value_type		  = properties_type::value_type;
		using properties_key_type		  = properties_type::key_type;
		using properties_mapped_type	  = properties_type::mapped_type;
		template<class T>
		using property_type = std::pair<const string_type, T>;

	private:
		/**
		 * @brief наименование типа транспортного средства (например: автобус, мотоцикл)
		 */
		property_type<string_type> m_vehicle_type_name{ L"Наименование транспорта", L"" };
		/**
		 * @brief максимальная скорость транспорта
		 */
		property_type<float> m_max_speed{ L"Максимальная скорость", 0 };
		/**
		 * @brief количество колес транспорта
		 * вероятно тип значения должен быть int8_t ?? (в угоду программной логики пусть будет количественный тип)
		 */
		property_type<size_t> m_wheel_count{ L"Количество колес", 0 };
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
		 * @brief Destroy the vehicle object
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
			for (auto &pair: m_properties)
			{
				stats += pair.first + L": " + pair.second + L"\n";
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
		template<class T>
		void add_property(const string_type &property_name, const T &value)
		{
			if constexpr (std::is_same_v<T, string_type>)
			{
				m_properties[property_name] = value;
			}
			else
			{
				m_properties[property_name] = std::to_wstring(value);
			}
		}
		/**
		 * @brief добавляет характеристику в таблицу характеристик транспорта
		 *
		 * @tparam T - тип значения характеристики
		 * @param value - пара (std::pair): значение и название характеристики
		 */
		template<class T>
		void add_property(const property_type<T> &value)
		{
			if constexpr (std::is_same_v<T, string_type>)
			{
				m_properties.insert(value);
			}
			else
			{
				m_properties[value.first] = std::to_wstring(value.second);
			}
		}
		/**
		 * @brief добавляет характеристику в таблицу характеристик транспорта
		 *
		 * @param value - пара (std::pair): значение и название характеристики
		 */
		void add_property(properties_value_type &&value)
		{
			m_properties.insert(std::move(value));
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
		 * @param property_name - название характеристики
		 */
		void remove_property(const string_type &property_name)
		{
			m_properties.erase(property_name);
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
} // namespace vehiclestats
