import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor
from esphome.const import CONF_ID
from . import dlms_ns, DLMSComponent

DEPENDENCIES = ["dlms"]

DLMSTextSensor = dlms_ns.class_("DLMSTextSensor", text_sensor.TextSensor, cg.Component)

CONF_DLMS_ID = "dlms_id"
CONF_OBIS_CODE = "obis_code"

CONFIG_SCHEMA = text_sensor.text_sensor_schema().extend(
    {
        cv.GenerateID(): cv.declare_id(DLMSTextSensor),
        cv.GenerateID(CONF_DLMS_ID): cv.use_id(DLMSComponent),
        cv.Required(CONF_OBIS_CODE): cv.string,
    }
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await text_sensor.register_text_sensor(var, config)
    await cg.register_component(var, config)
    
    parent = await cg.get_variable(config[CONF_DLMS_ID])
    cg.add(var.set_parent(parent))
    cg.add(var.set_obis_code(config[CONF_OBIS_CODE]))
    cg.add(parent.register_text_sensor(config[CONF_OBIS_CODE], var))
