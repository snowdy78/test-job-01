#include <map>
#include "vehiclestatsfwd.hpp"


namespace vehiclestats
{
	/**
	 * @brief абстрактный класс транспортного средства
	 *
	 */
	class vehicle
	{
	public:
		using properties_type			  = std::map<std::wstring, std::wstring>;
		using properties_iterator		  = properties_type::iterator;
		using properties_const_iterator	  = properties_type::const_iterator;
		using properties_reverse_iterator = properties_type::reverse_iterator;
		using properties_value_type		  = properties_type::value_type;
		using properties_key_type		  = properties_type::key_type;
		using properties_mapped_type	  = properties_type::mapped_type;

	private:
		std::pair<std::wstring, std::wstring> m_vehicle_type_name{ L"Наименование транспорта", L"" };
		std::pair<std::wstring, float> m_max_speed{ L"Максимальная скорость", 0 };
		// вероятно значение должно быть int8_t ?? (в угоду программной логики пусть будет количественный тип)
		std::pair<std::wstring, size_t> m_wheel_count{ L"Количество колес", 0 };
		properties_type m_properties;

	public:
		vehicle(
			float max_speed = 0, size_t wheel_count = 0,
			const std::wstring &vehicle_type_name = L"Неизвестный тип транспорта"
		)
		{
			m_max_speed.second		   = max_speed;
			m_wheel_count.second	   = wheel_count;
			m_vehicle_type_name.second = vehicle_type_name;
			add_property(m_vehicle_type_name);
			add_property(m_max_speed);
			add_property(m_wheel_count);
		}
		virtual ~vehicle() = 0;

		float max_speed() const
		{
			return m_max_speed.second;
		}
		size_t wheel_count() const
		{
			return m_wheel_count.second;
		}
		std::wstring stats() const
		{
			std::wstring stats;
			for (auto &pair: m_properties)
			{
				stats += pair.first + L": " + pair.second + L"\n";
			}
			return stats;
		}

	protected:
		template<class T>
		void add_property(const std::wstring &property_name, const T &value)
		{
			m_properties[property_name] = std::to_wstring(value);
		}
		template<class T>
		void add_property(const std::pair<properties_key_type, T> &value)
		{
			if constexpr (std::is_same_v<T, std::wstring>)
			{
				m_properties.insert(value);
			}
			else
			{
				m_properties[value.first] = std::to_wstring(value.second);
			}
		}
		void add_property(const std::wstring &property_name, const std::wstring &value)
		{
			m_properties[property_name] = value;
		}
		void add_property(properties_value_type &&value)
		{
			m_properties.insert(std::move(value));
		}
		void insert_property(properties_const_iterator pos, const properties_value_type &value)
		{
			m_properties.insert(pos, value);
		}
		void insert_property(properties_const_iterator pos, properties_value_type &&value)
		{
			m_properties.insert(pos, std::move(value));
		}
		void remove_property(const std::wstring &property_name)
		{
			m_properties.erase(property_name);
		}
		void remove_property(properties_const_iterator property_name)
		{
			m_properties.erase(property_name);
		}
	};

	inline vehicle::~vehicle() = default;
} // namespace vehiclestats
