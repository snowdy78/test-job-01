#include <fcntl.h>
#include <io.h>
#include <iostream>
#include <stdexcept>
#include "vhs.hpp"

int main(int argc, char *argv[])
{
	// взял это отсюда
	// https://ru.stackoverflow.com/questions/459154/%D0%A0%D1%83%D1%81%D1%81%D0%BA%D0%B8%D0%B9-%D1%8F%D0%B7%D1%8B%D0%BA-%D0%B2-%D0%BA%D0%BE%D0%BD%D1%81%D0%BE%D0%BB%D0%B8
	//
	_setmode(_fileno(stdout), _O_U16TEXT);
	_setmode(_fileno(stdin), _O_U16TEXT);
	_setmode(_fileno(stderr), _O_U16TEXT);
	////
	for (auto &vehicle_factory: vhs::vehicle_manager::instance())
	{
		auto vehicle = vehicle_factory->create();
<<<<<<< HEAD
		// решил получать наименование транспорта просто из самого объекта
=======
>>>>>>> 22abe8cc0180c91a7ce063d9543de6f97d77d29e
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
