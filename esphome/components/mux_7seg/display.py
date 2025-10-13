from esphome import pins
import esphome.codegen as cg
from esphome.components import display, pcf8574
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_LAMBDA

CONF_PCF8574 = "pcf8574"
CONF_COMMON1 = "common1"
CONF_COMMON2 = "common2"

mux_7seg_ns = cg.esphome_ns.namespace("mux_7seg")
Mux7SegComponent = mux_7seg_ns.class_("Mux7SegComponent", cg.PollingComponent)
Mux7SegComponentRef = Mux7SegComponent.operator("ref")

CONFIG_SCHEMA = display.BASIC_DISPLAY_SCHEMA.extend(
    {
        cv.GenerateID(): cv.declare_id(Mux7SegComponent),
        cv.Required(CONF_PCF8574): cv.use_id(pcf8574.PCF8574Component),
        cv.Required(CONF_COMMON1): pins.gpio_output_pin_schema,
        cv.Required(CONF_COMMON2): pins.gpio_output_pin_schema,
    }
).extend(cv.polling_component_schema("1s"))


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    pcf8574 = await cg.get_variable(config[CONF_PCF8574])
    cg.add(var.set_pcf8574(pcf8574))
    common1 = await cg.gpio_pin_expression(config[CONF_COMMON1])
    cg.add(var.set_common1_pin(common1))
    common2 = await cg.gpio_pin_expression(config[CONF_COMMON2])
    cg.add(var.set_common2_pin(common2))

    cg.add_define("USE_OTA_STATE_CALLBACK")

    if CONF_LAMBDA in config:
        lambda_ = await cg.process_lambda(
            config[CONF_LAMBDA], [(Mux7SegComponentRef, "it")], return_type=cg.void
        )
        cg.add(var.set_writer(lambda_))
