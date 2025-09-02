import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor
from esphome.const import (
    CONF_ID,
    DEVICE_CLASS_CURRENT,
    DEVICE_CLASS_ENERGY,
    DEVICE_CLASS_POWER,
    DEVICE_CLASS_VOLTAGE,
    STATE_CLASS_MEASUREMENT,
    STATE_CLASS_TOTAL_INCREASING,
    UNIT_AMPERE,
    UNIT_VOLT,
    UNIT_WATT,
    UNIT_WATT_HOURS,
)
from . import dlms_ns, DLMSComponent

DEPENDENCIES = ["dlms"]

DLMSSensor = dlms_ns.class_("DLMSSensor", sensor.Sensor, cg.Component)

CONF_DLMS_ID = "dlms_id"
CONF_OBIS_CODE = "obis_code"

# OBIS Code constants
OBIS_VOLTAGE_L1 = "1.0.32.7.0.255"
OBIS_VOLTAGE_L2 = "1.0.52.7.0.255"
OBIS_VOLTAGE_L3 = "1.0.72.7.0.255"
OBIS_CURRENT_L1 = "1.0.31.7.0.255"
OBIS_CURRENT_L2 = "1.0.51.7.0.255"
OBIS_CURRENT_L3 = "1.0.71.7.0.255"
OBIS_POWER_PLUS = "1.0.1.7.0.255"
OBIS_POWER_MINUS = "1.0.2.7.0.255"
OBIS_ENERGY_PLUS = "1.0.1.8.0.255"
OBIS_ENERGY_MINUS = "1.0.2.8.0.255"
OBIS_REACTIVE_ENERGY_PLUS = "1.0.3.8.0.255"
OBIS_REACTIVE_ENERGY_MINUS = "1.0.4.8.0.255"

CONFIG_SCHEMA = sensor.sensor_schema().extend(
    {
        cv.GenerateID(): cv.declare_id(DLMSSensor),
        cv.GenerateID(CONF_DLMS_ID): cv.use_id(DLMSComponent),
        cv.Required(CONF_OBIS_CODE): cv.string,
    }
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await sensor.register_sensor(var, config)
    await cg.register_component(var, config)
    
    parent = await cg.get_variable(config[CONF_DLMS_ID])
    cg.add(var.set_parent(parent))
    cg.add(var.set_obis_code(config[CONF_OBIS_CODE]))
    cg.add(parent.register_sensor(config[CONF_OBIS_CODE], var))
