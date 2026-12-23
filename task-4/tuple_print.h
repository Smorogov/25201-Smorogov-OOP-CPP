#pragma once

#include <cstddef>
#include <ostream>
#include <tuple>
#include <type_traits>

template <std::size_t Index, typename Ch, typename Tr, typename... Types>
typename std::enable_if<Index == sizeof...(Types), void>::type
printTupleElements(
    std::basic_ostream<Ch, Tr>&,
    const std::tuple<Types...>&) {
}

template <std::size_t Index, typename Ch, typename Tr, typename... Types>
typename std::enable_if<Index < sizeof...(Types), void>::type
printTupleElements(
    std::basic_ostream<Ch, Tr>& output,
    const std::tuple<Types...>& values) {
    if (Index > 0) {
        output.put(output.widen(','));
        output.put(output.widen(' '));
    }

    output << std::get<Index>(values);
    printTupleElements<Index + 1>(output, values);
}

// Оператор вывода кортежа.
template <typename Ch, typename Tr, typename... Types>
std::basic_ostream<Ch, Tr>& operator<<(
    std::basic_ostream<Ch, Tr>& output,
    const std::tuple<Types...>& values) {
    output.put(output.widen('('));
    printTupleElements<0>(output, values);
    output.put(output.widen(')'));

    return output;
}
