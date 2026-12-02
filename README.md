# STM32F303RE bare-metal

Проект для NUCLEO-F303RE без ОС, с официальными STM32 HAL и CMSIS. Пример мигает светодиодом LD2 на PA5 с интервалом 500 мс; используется HSI (8 МГц). Проект рассчитан на STM32F303RE (512 КБ Flash, 64 КБ основной SRAM); CCM RAM не используется.

## Зависимости

Нужны CMake 3.20+, Ninja и GNU Arm Embedded Toolchain (`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, `arm-none-eabi-size`) в PATH. CMSIS Core (ARM), CMSIS Device F3 и STM32F3 HAL (ST) подключены как Git-сабмодули. После клонирования выполните:

```sh
git submodule update --init --recursive
```

Либо клонируйте с `git clone --recurse-submodules <адрес>`.

## Сборка

В Zed откройте список задач (`task: spawn`) и запустите **CMake: configure and build**. Задачи находятся в `.zed/tasks.json`. Также можно собрать из терминала:

```sh
cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Результаты: `build/stm32f303_baremetal.elf`, `.hex`, `.bin` и `.map`.

## Прошивка

Установите OpenOCD и добавьте его в PATH, подключите Nucleo через встроенный ST-LINK и запустите в Zed задачу **STM32: build and flash**. Она собирает проект, прошивает ELF, проверяет записанные данные и перезапускает микроконтроллер. На Linux могут потребоваться права доступа к USB-устройству ST-LINK. Прошивка изменяет содержимое Flash микроконтроллера.

Для новых периферийных устройств включите соответствующие модули в `src/stm32f3xx_hal_conf.h` и добавьте их исходники в `CMakeLists.txt`. Инициализация конструкторов C++ не предусмотрена.
