/**
 * @file machine.hpp
 * @brief Register and segmented-memory state for virtual machines.
 *
 * @details Provides 8-, 16-, 32-, and 64-bit machine types. Each machine
 * stores named integer registers and named, zero-initialized memory segments.
 * A segment has a width-matched virtual pointer that can be positioned,
 * advanced, and used to read or write bytes.
 */

#pragma once
#ifndef ETL___VIRTUAL___MACHINE_HPP
#define ETL___VIRTUAL___MACHINE_HPP

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ptr_8.hpp"
#include "ptr_16.hpp"
#include "ptr_32.hpp"
#include "ptr_64.hpp"

namespace etl
{
    namespace Virtual
    {
        /**
         * @brief Byte storage used by virtual memory segments.
         */
        using data = std::vector<std::uint8_t>;

        /**
         * @brief Map type describing named segments by size and byte contents.
         *
         * @note This type is retained as a convenient public representation;
         * machine instances manage their segment state through their methods.
         */
        using segments = std::unordered_map<std::string, std::pair<std::size_t, data>>;

        namespace detail
        {
            template <typename Register, typename Pointer>
            class machine_storage
            {
            private:
                struct segment_state
                {
                    data bytes;
                    Pointer index;
                };

                std::unordered_map<std::string, Register> registers_;
                std::unordered_map<std::string, segment_state> segments_;

            public:
                using register_type = Register;
                using pointer_type = Pointer;

                /**
                 * @brief Inserts or updates a named register.
                 * @param name Register name.
                 * @param value Value to store.
                 */
                void set_register(const std::string& name, Register value)
                {
                    registers_[name] = value;
                }

                /**
                 * @brief Gets a register value.
                 * @param name Register name.
                 * @return The stored value.
                 * @throws std::out_of_range if the register does not exist.
                 */
                Register get_register(const std::string& name) const
                {
                    return registers_.at(name);
                }

                /**
                 * @brief Checks whether a register exists.
                 * @param name Register name.
                 * @return @c true if the register exists; otherwise @c false.
                 */
                bool has_register(const std::string& name) const
                {
                    return registers_.find(name) != registers_.end();
                }

                /**
                 * @brief Removes a register.
                 * @param name Register name.
                 * @return @c true if a register was removed; otherwise @c false.
                 */
                bool remove_register(const std::string& name)
                {
                    return registers_.erase(name) != 0;
                }

                /**
                 * @brief Removes all registers.
                 */
                void clear_registers() noexcept
                {
                    registers_.clear();
                }

                /**
                 * @brief Creates a zero-initialized memory segment.
                 * @param name Segment name.
                 * @param size Number of bytes to allocate.
                 * @throws std::invalid_argument if the name is already in use or
                 * the segment exceeds the addressable range of this machine.
                 */
                void add_segment(const std::string& name, std::size_t size)
                {
                    if (size != 0 &&
                        static_cast<std::uintmax_t>(size - 1) >
                            static_cast<std::uintmax_t>(std::numeric_limits<Register>::max()))
                    {
                        throw std::invalid_argument("Segment exceeds the machine address range");
                    }

                    auto result = segments_.emplace(
                        name, segment_state{data(size, std::uint8_t{0}), Pointer{}});
                    if (!result.second)
                    {
                        throw std::invalid_argument("A segment with this name already exists");
                    }
                }

                /**
                 * @brief Checks whether a memory segment exists.
                 * @param name Segment name.
                 * @return @c true if the segment exists; otherwise @c false.
                 */
                bool has_segment(const std::string& name) const
                {
                    return segments_.find(name) != segments_.end();
                }

                /**
                 * @brief Removes a memory segment and its pointer.
                 * @param name Segment name.
                 * @return @c true if a segment was removed; otherwise @c false.
                 */
                bool remove_segment(const std::string& name)
                {
                    return segments_.erase(name) != 0;
                }

                /**
                 * @brief Removes all memory segments.
                 */
                void clear_segments() noexcept
                {
                    segments_.clear();
                }

                /**
                 * @brief Gets the allocated size of a segment.
                 * @param name Segment name.
                 * @return Segment size in bytes.
                 * @throws std::out_of_range if the segment does not exist.
                 */
                std::size_t get_segment_size(const std::string& name) const
                {
                    return segments_.at(name).bytes.size();
                }

                /**
                 * @brief Reads one byte at an explicit segment offset.
                 * @param name Segment name.
                 * @param offset Zero-based byte offset.
                 * @return The byte at @p offset.
                 * @throws std::out_of_range if the segment or offset does not exist.
                 */
                std::uint8_t read_byte(const std::string& name, std::size_t offset) const
                {
                    return segments_.at(name).bytes.at(offset);
                }

                /**
                 * @brief Writes one byte at an explicit segment offset.
                 * @param name Segment name.
                 * @param offset Zero-based byte offset.
                 * @param value Byte to store.
                 * @throws std::out_of_range if the segment or offset does not exist.
                 */
                void write_byte(const std::string& name, std::size_t offset, std::uint8_t value)
                {
                    segments_.at(name).bytes.at(offset) = value;
                }

                /**
                 * @brief Sets the current byte index for a segment.
                 * @param name Segment name.
                 * @param offset Zero-based byte offset; must refer to an allocated byte.
                 * @throws std::out_of_range if the segment or offset does not exist.
                 */
                void set_segment_index(const std::string& name, std::size_t offset)
                {
                    auto& segment = segments_.at(name);
                    if (offset >= segment.bytes.size())
                    {
                        throw std::out_of_range("Segment index is outside the allocated memory");
                    }
                    segment.index.set(static_cast<Register>(offset));
                }

                /**
                 * @brief Gets the current virtual pointer for a segment.
                 * @param name Segment name.
                 * @return The segment's current pointer.
                 * @throws std::out_of_range if the segment does not exist.
                 */
                Pointer get_segment_index(const std::string& name) const
                {
                    return segments_.at(name).index;
                }

                /**
                 * @brief Reads the byte at the segment's current pointer.
                 * @param name Segment name.
                 * @return The byte at the current pointer.
                 * @throws std::out_of_range if the segment is empty or does not exist.
                 */
                std::uint8_t read_byte(const std::string& name) const
                {
                    const auto& segment = segments_.at(name);
                    return segment.bytes.at(segment.index.get());
                }

                /**
                 * @brief Writes a byte at the segment's current pointer.
                 * @param name Segment name.
                 * @param value Byte to store.
                 * @throws std::out_of_range if the segment is empty or does not exist.
                 */
                void write_byte(const std::string& name, std::uint8_t value)
                {
                    auto& segment = segments_.at(name);
                    segment.bytes.at(segment.index.get()) = value;
                }

                /**
                 * @brief Advances a segment pointer by one byte when possible.
                 * @param name Segment name.
                 * @return @c true if the pointer advanced; @c false at the segment's last byte.
                 * @throws std::out_of_range if the segment does not exist.
                 */
                bool advance_segment_index(const std::string& name)
                {
                    auto& segment = segments_.at(name);
                    const auto current = static_cast<std::size_t>(segment.index.get());
                    if (segment.bytes.empty() || current >= segment.bytes.size() - 1)
                    {
                        return false;
                    }

                    segment.index.set(static_cast<Register>(current + 1));
                    return true;
                }
            };
        }

        /**
         * @class machine_8
         * @brief Virtual machine state with 8-bit registers and segment pointers.
         *
         * Registers store @c uint8_t values. Segments contain zero-initialized
         * bytes and are addressable through 8-bit pointers.
         */
        class machine_8 : public detail::machine_storage<std::uint8_t, ptr_8>
        {
        };

        /**
         * @class machine_16
         * @brief Virtual machine state with 16-bit registers and segment pointers.
         *
         * Registers store @c uint16_t values. Segments contain zero-initialized
         * bytes and are addressable through 16-bit pointers.
         */
        class machine_16 : public detail::machine_storage<std::uint16_t, ptr_16>
        {
        };

        /**
         * @class machine_32
         * @brief Virtual machine state with 32-bit registers and segment pointers.
         *
         * Registers store @c uint32_t values. Segments contain zero-initialized
         * bytes and are addressable through 32-bit pointers.
         */
        class machine_32 : public detail::machine_storage<std::uint32_t, ptr_32>
        {
        };

        /**
         * @class machine_64
         * @brief Virtual machine state with 64-bit registers and segment pointers.
         *
         * Registers store @c uint64_t values. Segments contain zero-initialized
         * bytes and are addressable through 64-bit pointers.
         */
        class machine_64 : public detail::machine_storage<std::uint64_t, ptr_64>
        {
        };
    }
}

#endif // ETL___VIRTUAL___MACHINE_HPP
