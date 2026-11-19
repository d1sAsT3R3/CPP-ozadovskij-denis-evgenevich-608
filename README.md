1. g++ -std=c++17 -Wall -Wextra Park.cpp ServiceCenter.cpp main.cpp -o fleet

2. InventoryItem (abstract)
├── NamedItem
│   ├── Helmet
│   ├── DockStation : NamedItem + EnergyConsumer        (множественное)
│   └── Rental : virtual public NamedItem
│       ├── Bike
│       └── Transport : Rental + PoweredItem
│            │  (PoweredItem : virtual public NamedItem + EnergyConsumer)
│            ├── ElectricScooter
│            ├── ElectricBike
│            ├── Car           (креатив)
│            └── SportBike     (креатив)


3. Умные указатели

unique_ptr: Park единолично владеет позициями (vector из Entry, внутри unique_ptr<InventoryItem>). Транспорт так же единолично владеет своим двигателем (unique_ptr<Engine>). У каждого объекта один владелец, поэтому память освобождается сама и delete нигде не нужен.

shared_ptr: shared_ptr<const ModelSpec> хранит модель и простоту для новичка, на неё могут ссылаться несколько единиц одной модели. Сейчас в main для каждой единицы создал своя спецификация, общий каталог моделей можно добавить позже. Ещё shared_ptr<int> использовал как маячок позиции, зачем он нужен, описано ниже.

weak_ptr: витрина focus и show_focus. weak_ptr нельзя создать из unique_ptr, поэтому у каждой позиции есть маячок shared_ptr<int>, а витрина наблюдает за ним. При remove запись удаляется вместе с маячком, и weak_ptr становится expired. Если фокус ни разу не ставили, печатается removed, если позицию удалили, печатается expired, иначе печатается сама позиция.

4. Исключения

Все исключения наследуются от FleetError, а тот от std::exception. Они бросаются внутри конструкторов и методов Park, а сообщение error: печатается только в catch в main. Объект сначала создаётся целиком, потом проходит техосмотр и только потом попадает в vector, поэтому после ошибки парк не меняется.

1. InspectionRejected - техосмотр отклонил устройство, в имени есть broken в любом регистре.
2. ScoreError - простота вне диапазона 1..10 или введено не число.
3. EnergyError - энергия отрицательная или введено не число.
4. IDError - пустой инвентарный номер.
5. InvalidCapacity - число дверей вне 2..6, скорость вне 25..45 или нулевая ёмкость Registry.
6. RegistryOverflow - журнал Registry переполнен.
7. OutOfRange - обращение к Registry по индексу вне границ.
8. DuplicateId - позиция с таким инвентарным номером уже есть в парке.
9. NotFound - remove или focus для несуществующего номера.
10. FleetError - неизвестная команда или неизвестный вид в add.

ScoreError, EnergyError, IDError, InvalidCapacity, RegistryOverflow и OutOfRange дополнительно наследуются от InvalidArgument.

5. Registry<Container, Capacity> в Registry.hpp — журнал с add/size/operator[]/operator<<. Используется в Park::rejectedLog_ (Registry<std::vector<std::string>, 128>), куда пишутся id отклонённых на техосмотре. Команда rejected печатает содержимое через operator<<.


Main:
  Если честно тут сложнее было все catch, try и  throw, я как-то пропустил данные методы на лекции, так что попросил нейронку помочь объяснить что это такое, и некоторые строчки main

Park:
  спросил основнные функции у нейронки, какие должны быть, что должно выполняться, дальше структуру Park.cpp написал сам

Inventory.hpp:
  Написал каждую функцию виртуально, потому что мы хотим переопределить id, decribe, name для каждого объекта.
  
Registry.hpp:
  Требование от Container, чтобы он имел push_back, size, operator[], и value_type.
  Сделал для того, что вдруг список зарегестрированных вещей надо в облаке на сайте, поэтому пусть
  сами подставляют свой контейнер.
Error.hpp:
  Честно не очень понял, как синтаксисно работать с expcention, как наследоваться от него на семинаре, поэтому
  спросил что должно содержаться в Error.hpp у Claude, дальше сам написал структуру ошибок

 