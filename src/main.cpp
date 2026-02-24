#include <clocale>
#include <iostream>
#include <stdexcept>
#include "vhs.hpp"

int main(int argc, char *argv[])
{
	setlocale(LC_ALL, "Russian");
	for (auto &vehicle_factory: vhs::vehicle_manager::instance())
	{
		auto vehicle = vehicle_factory->create();
		// решил получать наименование транспорта просто из самого объекта
		std::wcout << vehicle_factory->vehicle_id() << " - " << vehicle->get_property(0).value() << std::endl;
	}
	for (int v_id = 1; v_id < argc; v_id++)
	{
		std::wcout << std::endl;
		try
		{
			auto vehicle = vhs::vehicle_manager::instance().create(std::stoi(argv[v_id]));
			std::wcout << vehicle->stats() << std::endl;
		}
		catch (std::out_of_range &e)
		{
			std::wcerr << L"НЕИЗВЕСТНЫЙ ТИП ТРАНСПОРТА" << std::endl;
		}
	}
	return 0;
}
