/**
 * @file control.hpp
 * @brief Proportional, integral, and derivative controllers.
 *
 * Integral and derivative controllers keep state between successive calls to
 * @c compute(time), so sample times must be strictly increasing. Computed
 * results are retained in an @c std::unordered_map. The @c std::function and
 * @c std::unordered_map names are aliases for standard C++ types.
 * @author Ali Lafi
 * @date 2024-06
 */

#include "bfs.hpp"
 
 
#include <cmath>
#include <functional>
#include <stdexcept>
#include <utility>

#pragma once
#ifndef ETL___PID_HPP
#define ETL___PID_HPP

namespace etl
{
    namespace detail
    {
        inline void validate_controller_sample(
            const std::function<double(double)> &input_function,
            double time)
        {
            if (!std::isfinite(time))
                throw std::invalid_argument("Controller sample time must be finite");
            if (!input_function)
                throw std::logic_error("Controller input function is not set");
        }

        inline void validate_controller_time(double time, double previous_time)
        {
            if (time <= previous_time)
                throw std::invalid_argument("Controller sample times must be strictly increasing");
        }

        template <typename Controller>
        void compute_controller_over_time(
            Controller &controller,
            double start_time,
            double end_time,
            double time_step)
        {
            if (!std::isfinite(start_time) || !std::isfinite(end_time) ||
                !std::isfinite(time_step) || time_step <= 0.0)
                throw std::invalid_argument("Controller times must be finite and time_step must be positive");

            if (start_time > end_time)
                return;

            for (double time = start_time;;)
            {
                controller.compute(time);
                if (end_time - time < time_step)
                    break;

                const double next_time = time + time_step;
                if (!std::isfinite(next_time) || next_time <= time)
                    throw std::overflow_error("Controller time_step does not advance time");
                time = next_time;
            }
        }
    }

    class p_controller;
    class i_controller;
    class d_controller;
    
    /**
     * @brief Proportional controller computing @c Kp*(setpoint-input(time)).
     */
    class p_controller
    {
    private:
        double kp = 0.0;
        double setpoint = 0.0;
        std::function<double(double)> input_function;
        std::unordered_map<double, double> output_values;

    public:
        p_controller() noexcept : 
        kp(0.0),
        setpoint(0.0),
        input_function(nullptr) {}
        
        p_controller(const p_controller &other) :
        kp(other.kp),
        setpoint(other.setpoint),
        input_function(other.input_function),
        output_values(other.output_values) {}
        
        p_controller(double Kp, double Setpoint,
        std::function<double(double)> InputFunction) :
        kp(Kp), 
        setpoint(Setpoint),
        input_function(std::move(InputFunction)) {}
        
        /// @brief Reset controller parameters and recorded outputs.
        inline void reset() noexcept
        {
            kp = 0.0;
            setpoint = 0.0;
            input_function = nullptr;
            output_values.clear();
        }
        
        /// @brief Replace the input function.
        inline void reset_input_function(std::function<double(double)> InputFunction) { input_function = std::move(InputFunction); }
        
        /// @brief Replace the proportional gain.
        inline void reset_kp(double Kp) noexcept { kp = Kp; }

        /// @brief Replace the desired process value.
        inline void reset_setpoint(double Setpoint) noexcept { setpoint = Setpoint; }
        
        /// @brief Set all controller parameters.
        inline void set(
            double Kp, 
            double Setpoint,
            std::function<double(double)> InputFunction)
        {
            kp = Kp;
            setpoint = Setpoint;
            input_function = std::move(InputFunction);
        }
        
        /// @return The proportional gain.
        inline constexpr double get_kp() const noexcept { return kp; }
        
        /// @return The desired process value.
        inline constexpr double get_setpoint() const noexcept { return setpoint; }

        /// @return The input function.
        inline const std::function<double(double)> &get_input_function() const noexcept { return input_function; }
        
        /**
         * @brief Compute and record the proportional output at @p time.
         * @throws std::invalid_argument if @p time is not finite.
         * @throws std::logic_error if no input function is set.
         */
        inline double compute(double time)
        {
            detail::validate_controller_sample(input_function, time);
            const double output = kp * (setpoint - input_function(time));
            output_values[time] = output;
            return output;
        }

        /**
         * @brief Compute samples from start through end using the given step.
         * @throws std::invalid_argument if the times are non-finite or the
         *         step is not positive.
         * @throws std::overflow_error if the step cannot advance the sample time.
         */
        inline void compute_over_time(
            double start_time,
            double end_time,
            double time_step)
        {
            detail::compute_controller_over_time(*this, start_time, end_time, time_step);
        }

        /// @return Recorded outputs keyed by sample time.
        inline const std::unordered_map<double, double> &get_output_values() const noexcept { return output_values; }

        /// @brief Reserve buckets for a known number of output samples.
        inline void reserve_output_values(std::size_t capacity) { output_values.reserve(capacity); }

        /// @brief Clear recorded outputs without changing controller settings.
        inline void clear_output_values() noexcept { output_values.clear(); }
        
        /// @return Whether parameters are default and no output is recorded.
        inline bool is_empty() const noexcept
        {
            return (kp == 0.0) &&
                   (setpoint == 0.0) &&
                   (input_function == nullptr) &&
                   (output_values.empty());
        }
        
        inline bool operator!=(const p_controller &other) const { return !(*this == other); }
        
        inline void operator=(std::function<double(double)> InputFunction) { input_function = std::move(InputFunction); }
        
        inline void operator=(const p_controller &other)
        {
            if (this != &other)
            {
                kp = other.kp;
                setpoint = other.setpoint;
                input_function = other.input_function;
                output_values = other.output_values;
            }
        }

        inline bool operator==(const p_controller &other) const
        {
            return (kp == other.kp) &&
                   (setpoint == other.setpoint) &&
                   (input_function.target_type() == other.input_function.target_type()) &&
                   (output_values == other.output_values);
        }
        
        void operator<<(const i_controller &other);
        
        void operator<<(const d_controller &other);
        
        void operator>>(i_controller &other) const;
        
        void operator>>(d_controller &other) const;
    };

    /**
     * @brief Integral controller using cumulative trapezoidal integration.
     *
     * The first sample initializes the integration interval and returns zero.
     * Later calls accumulate the area under the error curve. Sample times must
     * be strictly increasing.
     */
    class i_controller
    {
    private:
        double ki = 0.0;
        double setpoint = 0.0;
        std::function<double(double)> input_function;
        std::unordered_map<double, double> output_values;
        double accumulated_error = 0.0;
        double previous_error = 0.0;
        double previous_time = 0.0;
        bool has_previous_sample = false;

        void reset_integral_state() noexcept
        {
            accumulated_error = 0.0;
            previous_error = 0.0;
            previous_time = 0.0;
            has_previous_sample = false;
        }

    public:
        i_controller() :
        ki(0.0),
        setpoint(0.0),
        input_function(nullptr) {}
        
        i_controller(const i_controller &other) :
        ki(other.ki),
        setpoint(other.setpoint),
        input_function(other.input_function),
        output_values(other.output_values),
        accumulated_error(other.accumulated_error),
        previous_error(other.previous_error),
        previous_time(other.previous_time),
        has_previous_sample(other.has_previous_sample) {}

        i_controller(double Ki, double Setpoint,
        std::function<double(double)> InputFunction) :
        ki(Ki), 
        setpoint(Setpoint),
        input_function(std::move(InputFunction)) {}

        /// @brief Reset parameters, integration state, and recorded outputs.
        inline void reset() noexcept
        {
            ki = 0.0;
            setpoint = 0.0;
            input_function = nullptr;
            output_values.clear();
            reset_integral_state();
        }

        /// @brief Replace the input function and restart integration.
        inline void reset_input_function(std::function<double(double)> InputFunction)
        {
            input_function = std::move(InputFunction);
            reset_integral_state();
        }
        
        /// @brief Replace the integral gain and restart integration.
        inline void reset_ki(double Ki) noexcept
        {
            ki = Ki;
            reset_integral_state();
        }
        
        /// @brief Replace the setpoint and restart integration.
        inline void reset_setpoint(double Setpoint) noexcept
        {
            setpoint = Setpoint;
            reset_integral_state();
        }
        
        /// @return The integral gain.
        inline constexpr double get_ki() const noexcept { return ki; }

        /// @brief Set all controller parameters and restart integration.
        inline void set(double Ki, double Setpoint,
            std::function<double(double)> InputFunction)
        {
            ki = Ki;
            setpoint = Setpoint;
            input_function = std::move(InputFunction);
            reset_integral_state();
        }

        /// @return The desired process value.
        inline constexpr double get_setpoint() const noexcept { return setpoint; }
        
        /// @return The input function.
        inline const std::function<double(double)> &get_input_function() const noexcept { return input_function; }

        /**
         * @brief Integrate the process error through @p time and record output.
         * @throws std::invalid_argument if @p time is non-finite or not greater
         *         than the previous sample time.
         * @throws std::logic_error if no input function is set.
         */
        inline double compute(double time)
        {
            detail::validate_controller_sample(input_function, time);
            if (has_previous_sample)
                detail::validate_controller_time(time, previous_time);

            const double error = setpoint - input_function(time);
            if (has_previous_sample)
                accumulated_error += (previous_error + error) * 0.5 * (time - previous_time);

            previous_error = error;
            previous_time = time;
            has_previous_sample = true;

            const double output = ki * accumulated_error;
            output_values[time] = output;
            return output;
        }

        /**
         * @brief Compute samples from start through end using the given step.
         * @throws std::invalid_argument if the times are non-finite or the
         *         step is not positive.
         * @throws std::overflow_error if the step cannot advance the sample time.
         */
        inline void compute_over_time(
            double start_time,
            double end_time,
            double time_step)
        {
            detail::compute_controller_over_time(*this, start_time, end_time, time_step);
        }

        /// @return Recorded outputs keyed by sample time.
        inline const std::unordered_map<double, double> &get_output_values() const noexcept { return output_values; }

        /// @brief Reserve buckets for a known number of output samples.
        inline void reserve_output_values(std::size_t capacity) { output_values.reserve(capacity); }

        /// @brief Clear recorded outputs without changing controller state.
        inline void clear_output_values() noexcept { output_values.clear(); }

        /// @return Whether parameters are default and no output is recorded.
        inline bool is_empty() const noexcept
        {
            return (ki == 0.0) &&
                   (setpoint == 0.0) &&
                   (input_function == nullptr) &&
                   (output_values.empty());
        }

        inline void operator=(std::function<double(double)> InputFunction)
        {
            reset_input_function(std::move(InputFunction));
        }

        inline void operator=(const i_controller &other)
        {
            if (this != &other)
            {
                ki = other.ki;
                setpoint = other.setpoint;
                input_function = other.input_function;
                output_values = other.output_values;
                accumulated_error = other.accumulated_error;
                previous_error = other.previous_error;
                previous_time = other.previous_time;
                has_previous_sample = other.has_previous_sample;
            }
        }

        inline bool operator!=(const i_controller &other) const { return !(*this == other); }

        inline bool operator==(const i_controller &other) const
        {
            return (ki == other.ki) &&
                   (setpoint == other.setpoint) &&
                   (input_function.target_type() == other.input_function.target_type()) &&
                   (output_values == other.output_values) &&
                   (accumulated_error == other.accumulated_error) &&
                   (previous_error == other.previous_error) &&
                   (previous_time == other.previous_time) &&
                   (has_previous_sample == other.has_previous_sample);
        }

        inline void operator<<(const p_controller &other)
        {
            set(other.get_kp(), other.get_setpoint(), other.get_input_function());
            output_values = other.get_output_values();
        }

        void operator<<(const d_controller &other);

        inline void operator>>(p_controller &other) const { other.set(ki, setpoint, input_function); }

        void operator>>(d_controller &other) const;
    };

    /**
     * @brief Derivative controller using the change in input between samples.
     *
     * Differentiating the measured input avoids a derivative kick from a
     * setpoint change. The first sample returns zero; later sample times must
     * be strictly increasing.
     */
    class d_controller
    {
    private:
        double kd = 0.0;
        double setpoint = 0.0;
        std::function<double(double)> input_function;
        std::unordered_map<double, double> output_values;
        double previous_input = 0.0;
        double previous_time = 0.0;
        bool has_previous_sample = false;

        void reset_derivative_state() noexcept
        {
            previous_input = 0.0;
            previous_time = 0.0;
            has_previous_sample = false;
        }

    protected:
        double Derivate(std::function<double(double)> f, double x, double h)
        {
            if (!f)
                throw std::logic_error("Derivative input function is not set");
            if (!std::isfinite(h) || h <= 0.0)
                throw std::invalid_argument("Derivative step must be positive and finite");
            return (f(x + h) - f(x - h)) / (2.0 * h);
        }

    public:
        d_controller() :
        kd(0.0),
        setpoint(0.0), 
        input_function(nullptr) {}

        d_controller(const d_controller &other) :
        kd(other.kd),
        setpoint(other.setpoint),
        input_function(other.input_function),
        output_values(other.output_values),
        previous_input(other.previous_input),
        previous_time(other.previous_time),
        has_previous_sample(other.has_previous_sample) {}
        
        d_controller(double Kd, double Setpoint,
        std::function<double(double)> InputFunction) :
        kd(Kd), 
        setpoint(Setpoint),
        input_function(std::move(InputFunction)) {}
        
        /// @brief Set all controller parameters and restart derivative state.
        inline void set(double Kd, double Setpoint,
            std::function<double(double)> InputFunction)
        {
            kd = Kd;
            setpoint = Setpoint;
            input_function = std::move(InputFunction);
            reset_derivative_state();
        }

        /// @return The derivative gain.
        inline constexpr double get_kd() const noexcept { return kd; }
        
        /// @return The desired process value.
        inline constexpr double get_setpoint() const noexcept { return setpoint; }
        
        /// @return The input function.
        inline const std::function<double(double)> &get_input_function() const noexcept { return input_function; }
        
        /// @brief Reset parameters, derivative state, and recorded outputs.
        inline void reset() noexcept
        {
            kd = 0.0;
            setpoint = 0.0;
            input_function = nullptr;
            output_values.clear();
            reset_derivative_state();
        }

        /// @brief Replace the derivative gain and restart derivative state.
        inline void reset_kd(double Kd) noexcept
        {
            kd = Kd;
            reset_derivative_state();
        }

        /// @brief Replace the setpoint and restart derivative state.
        inline void reset_setpoint(double Setpoint) noexcept
        {
            setpoint = Setpoint;
            reset_derivative_state();
        }
        
        /// @brief Replace the input function and restart derivative state.
        inline void reset_input_function(std::function<double(double)> InputFunction)
        {
            input_function = std::move(InputFunction);
            reset_derivative_state();
        }

        /**
         * @brief Compute the derivative output at @p time and record it.
         * @throws std::invalid_argument if @p time is non-finite or not greater
         *         than the previous sample time.
         * @throws std::logic_error if no input function is set.
         */
        inline double compute(double time)
        {
            detail::validate_controller_sample(input_function, time);
            if (has_previous_sample)
                detail::validate_controller_time(time, previous_time);

            const double input = input_function(time);
            double output = 0.0;
            if (has_previous_sample)
                output = -kd * (input - previous_input) / (time - previous_time);

            previous_input = input;
            previous_time = time;
            has_previous_sample = true;
            output_values[time] = output;
            return output;
        }

        /**
         * @brief Compute samples from start through end using the given step.
         * @throws std::invalid_argument if the times are non-finite or the
         *         step is not positive.
         * @throws std::overflow_error if the step cannot advance the sample time.
         */
        inline void compute_over_time(
            double start_time,
            double end_time,
            double time_step)
        {
            detail::compute_controller_over_time(*this, start_time, end_time, time_step);
        }

        /// @return Recorded outputs keyed by sample time.
        inline const std::unordered_map<double, double> &get_output_values() const noexcept { return output_values; }

        /// @brief Reserve buckets for a known number of output samples.
        inline void reserve_output_values(std::size_t capacity) { output_values.reserve(capacity); }

        /// @brief Clear recorded outputs without changing controller state.
        inline void clear_output_values() noexcept { output_values.clear(); }
        
        /// @return Whether parameters are default and no output is recorded.
        inline bool is_empty() const noexcept
        {
            return (kd == 0.0) &&
                   (setpoint == 0.0) &&
                   (input_function == nullptr) &&
                   (output_values.empty());
        }

        inline void operator=(std::function<double(double)> InputFunction)
        {
            reset_input_function(std::move(InputFunction));
        }

        inline void operator=(const d_controller &other)
        {
            if (this != &other)
            {
                kd = other.kd;
                setpoint = other.setpoint;
                input_function = other.input_function;
                output_values = other.output_values;
                previous_input = other.previous_input;
                previous_time = other.previous_time;
                has_previous_sample = other.has_previous_sample;
            }
        }

        inline bool operator==(const d_controller &other) const
        {
            return (kd == other.kd) &&
                   (setpoint == other.setpoint) &&
                   (input_function.target_type() == other.input_function.target_type()) &&
                   (output_values == other.output_values) &&
                   (previous_input == other.previous_input) &&
                   (previous_time == other.previous_time) &&
                   (has_previous_sample == other.has_previous_sample);
        }

        inline void operator<<(const i_controller &other)
        {
            set(other.get_ki(), other.get_setpoint(), other.get_input_function());
            output_values = other.get_output_values();
        }

        inline void operator<<(const p_controller &other)
        {
            set(other.get_kp(), other.get_setpoint(), other.get_input_function());
            output_values = other.get_output_values();
        }

        inline void operator>>(i_controller &other) { other.set(kd, setpoint, input_function); }
    
        inline void operator>>(p_controller &other) { other.set(kd, setpoint, input_function); }
    };

    inline void p_controller::operator<<(const i_controller &other)
    {
        kp = other.get_ki();
        setpoint = other.get_setpoint();
        input_function = other.get_input_function();
        output_values = other.get_output_values();
    }

    inline void p_controller::operator<<(const d_controller &other)
    {
        kp = other.get_kd();
        setpoint = other.get_setpoint();
        input_function = other.get_input_function();
        output_values = other.get_output_values();
    }

    inline void p_controller::operator>>(i_controller &other) const
    {
        other.set(kp, setpoint, input_function);
    }

    inline void p_controller::operator>>(d_controller &other) const
    {
        other.set(kp, setpoint, input_function);
    }

    inline void i_controller::operator<<(const d_controller &other)
    {
        set(other.get_kd(), other.get_setpoint(), other.get_input_function());
        output_values = other.get_output_values();
    }

    inline void i_controller::operator>>(d_controller &other) const
    {
        other.set(ki, setpoint, input_function);
    }

    /**
     * @brief Container for proportional, integral, and derivative components.
     *
     * This class exposes its component controllers for configuration. It does
     * not yet interpret @c state_form or combine component outputs.
     */
    class block_controller
    {
    private:
        bfs_16 state_form; // will indicate the type of the controller and the combination if it sireses or parallel
        p_controller p_controller;
        i_controller i_controller;
        d_controller d_controller;

    public:
        block_controller() noexcept : 
        state_form((uint16_t)0),
        p_controller(), 
        i_controller(), 
        d_controller() {}
        
        block_controller(const block_controller &other) :
        state_form(other.state_form),
        p_controller(other.p_controller),
        i_controller(other.i_controller),
        d_controller(other.d_controller) {}

        /// @brief Access the proportional component.
        inline etl::p_controller &proportional() noexcept { return p_controller; }

        /// @brief Access the proportional component without modification.
        inline const etl::p_controller &proportional() const noexcept { return p_controller; }

        /// @brief Access the integral component.
        inline etl::i_controller &integral() noexcept { return i_controller; }

        /// @brief Access the integral component without modification.
        inline const etl::i_controller &integral() const noexcept { return i_controller; }

        /// @brief Access the derivative component.
        inline etl::d_controller &derivative() noexcept { return d_controller; }

        /// @brief Access the derivative component without modification.
        inline const etl::d_controller &derivative() const noexcept { return d_controller; }
        
        /// @brief Reset the state form and all component controllers.
        inline void reset() noexcept
        {
            state_form.reset_all();
            p_controller.reset();
            i_controller.reset();
            d_controller.reset();
        }
    };
}

#endif // ETL___PID_HPP