# fichier Python utilisé par ESPHome pour déclarer le composant dans la config


import esphome.codegen as cg
import esphome.config_validation as cv  
from esphome.const import CONF_SPI, CONF_ID
from esphome.components import spi, gpio


DEPENDENCIES = ['spi']


si4684_ns = cg.esphome_ns.namespace('si4684')
SI4684 = si4684_ns.class_('SI4684Component', cg.PollingComponent)


CONFIG_SCHEMA = cv.Schema({
cv.GenerateID(): cv.declare_id(SI4684),
cv.Required('cs_pin'): gpio.gpio_output_pin_schema,
cv.Required('reset_pin'): gpio.gpio_output_pin_schema,
cv.Required('int_pin'): gpio.gpio_input_pin_schema,
}).extend(spi.SPI_DEVICE_SCHEMA)




def to_code(config):
    spi_obj = yield spi.get_spi_device(config)
    cs = yield gpio.new_gpio_pin(config["cs_pin"])
    rst = yield gpio.new_gpio_pin(config["reset_pin"])
    intp = yield gpio.new_gpio_pin(config["int_pin"])


    var = cg.new_Pvariable(config["id"], spi_obj, cs, rst, intp)
    yield cg.register_component(var, config)