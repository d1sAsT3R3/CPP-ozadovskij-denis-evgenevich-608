Concepts:
CanPrint<T> - значение можно вывести в ostream.
CanCompare<T> - значения можно сравнить на равенство.
Pair<First, Second> требует CanPrint и CanCompare для обоих типов.
Пример, для которого Pair не компилируется: Pair<std::vector<int>, int>.
У vector<int> нет operator<<, поэтому условие CanPrint не выполняется.
Сделал дополнение - это метод swap_parts. Возвращает новую пару Pair<Second, First>
с переставленными first и second.