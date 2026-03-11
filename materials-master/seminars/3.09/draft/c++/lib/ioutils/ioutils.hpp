/**
 * @file ioutils.hpp
 * @brief Единая точка подключения библиотеки ioutils.
 *
 * Подключает все подмодули: ядро (utils, format), типы (ioint, iofloat, iostring),
 * контейнеры (node, stack, queue), деревья (tree, tree_print). Достаточно одного
 * #include "ioutils.hpp" для доступа к вводу/выводу, БДП и выводу дерева на экран.
 *
 * @author ioutils
 * @date 2026-03-06
 */

#ifndef IOUTILS_HPP
#define IOUTILS_HPP

// Ядро
#include "core/utils.hpp"
#include "core/format.hpp"

// Типы
#include "types/ioint.hpp"
#include "types/iofloat.hpp"
#include "types/iostring.hpp"

// Контейнеры
#include "lists/node.hpp"
#include "lists/stack.hpp"
#include "lists/queue.hpp"

// Деревья
#include "trees/tree.hpp"
#include "trees/tree_print.hpp"

#endif // IOUTILS_HPP