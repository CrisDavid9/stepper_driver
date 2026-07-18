#include "../include/stepper_driver/stepper_driver.hpp"

#include <pluginlib/class_list_macros.hpp>

#include <fcntl.h>
#include <unistd.h>
#include <sstream>
#include <iomanip>
#include <exception>

using hardware_interface::CallbackReturn;
using hardware_interface::return_type;

namespace stepper_driver
{

CallbackReturn StepperHardware::on_init(
    const hardware_interface::HardwareInfo & info)
{
  if (hardware_interface::SystemInterface::on_init(info) != CallbackReturn::SUCCESS)
  {
    return CallbackReturn::ERROR;
  }

  if (!info.hardware_parameters.count("shaft_name") ||
      !info.hardware_parameters.count("device")) 
  {
        RCLCPP_ERROR(rclcpp::get_logger("StepperHardware"),
                    "Missing hadrware parameters");
        
        return CallbackReturn::ERROR;
  }

  shaft_ = info.hardware_parameters.at("shaft_name");
  device_ = info.hardware_parameters.at("device");

  return CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface>
StepperHardware::export_state_interfaces()
{
  std::vector<hardware_interface::StateInterface> interfaces;

  interfaces.emplace_back(
    shaft_,
    "steps",
    &steps_
  );

  interfaces.emplace_back(
    shaft_,
    hardware_interface::HW_IF_POSITION,
    &radians_
  );

  return interfaces;
}

std::vector<hardware_interface::CommandInterface>
StepperHardware::export_command_interfaces()
{
  std::vector<hardware_interface::CommandInterface> interfaces;

  interfaces.emplace_back(
    shaft_,
    "direction",
    &direction_
  );

  return interfaces;
}

CallbackReturn StepperHardware::on_activate(
    const rclcpp_lifecycle::State &)
{
  serial_.Open(device_);
  serial_.SetBaudRate(LibSerial::BaudRate::BAUD_115200);

  std::this_thread::sleep_for(std::chrono::seconds(2));

  direction_ = 1;

  return CallbackReturn::SUCCESS;
}

CallbackReturn StepperHardware::on_deactivate(
    const rclcpp_lifecycle::State &)
{
  if (serial_.IsOpen())
  {
    serial_.Close();
  }  

  return CallbackReturn::SUCCESS;
}

return_type StepperHardware::read(
    const rclcpp::Time &,
    const rclcpp::Duration & period)
{
    std::string count;
    std::string angle;

    try
    {
        serial_.ReadLine(count, '\n', 2);
        serial_.ReadLine(angle, '\n', 2);
    }
    catch (const std::exception &e)
    {
        RCLCPP_WARN(
            rclcpp::get_logger("StepperHardware"),
            "Serial read failed: %s",
            e.what());

        return return_type::OK;
    }

    // Remove CR/LF
    count.erase(std::remove(count.begin(), count.end(), '\r'), count.end());
    count.erase(std::remove(count.begin(), count.end(), '\n'), count.end());
    angle.erase(std::remove(angle.begin(), angle.end(), '\r'), angle.end());
    angle.erase(std::remove(angle.begin(), angle.end(), '\n'), angle.end());

    if (count.empty() || angle.empty())
    {
        RCLCPP_WARN(
            rclcpp::get_logger("StepperHardware"),
            "Received empty line");

        return return_type::OK;
    }

    try
    {
        steps_ = std::stod(count);
        radians_ = std::stod(angle);

        /*RCLCPP_INFO(
        rclcpp::get_logger("StepperHardware"),
        "Steps: %.2f, Radians: %.4f",
        steps_,
        radians_);*/
    }
    catch (const std::exception &e)
    {
        RCLCPP_ERROR(
            rclcpp::get_logger("StepperHardware"),
            "Invalid double");

        return return_type::OK;
    }

    return return_type::OK;
}

return_type StepperHardware::write(
    const rclcpp::Time &,
    const rclcpp::Duration &)
{
    std::stringstream ss;
    ss  << direction_
        << "\n";

    serial_.Write(ss.str());

    return return_type::OK;
}

}

PLUGINLIB_EXPORT_CLASS(
    stepper_driver::StepperHardware,
    hardware_interface::SystemInterface)