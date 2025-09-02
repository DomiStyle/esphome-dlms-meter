import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import uart
from esphome.const import CONF_ID, CONF_UPDATE_INTERVAL
from esphome.core import CORE

DEPENDENCIES = ["uart"]

dlms_ns = cg.esphome_ns.namespace("dlms")
DLMSComponent = dlms_ns.class_("DLMSComponent", cg.Component, uart.UARTDevice)

CONF_DECRYPTION_KEY = "decryption_key"

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(DLMSComponent),
            cv.Optional(CONF_DECRYPTION_KEY): cv.string,
            cv.Optional(CONF_UPDATE_INTERVAL, default="30s"): cv.positive_time_period_milliseconds,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(uart.UART_DEVICE_SCHEMA)
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)
    
    if CONF_DECRYPTION_KEY in config:
        key_str = config[CONF_DECRYPTION_KEY]
        # Convert hex string to byte array
        if len(key_str) == 32:  # 16 bytes * 2 hex chars
            key_bytes = [int(key_str[i:i+2], 16) for i in range(0, len(key_str), 2)]
            cg.add(var.set_decryption_key(key_bytes))
    
    cg.add(var.set_update_interval(config[CONF_UPDATE_INTERVAL]))
