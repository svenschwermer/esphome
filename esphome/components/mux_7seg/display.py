from esphome import pins
import esphome.codegen as cg
from esphome.components import display
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_LAMBDA

CONF_COMMON_1 = "common_1"
CONF_COMMON_2 = "common_2"
CONF_SEGMENT_A = "seg_a"
CONF_SEGMENT_B = "seg_b"
CONF_SEGMENT_C = "seg_c"
CONF_SEGMENT_D = "seg_d"
CONF_SEGMENT_E = "seg_e"
CONF_SEGMENT_F = "seg_f"
CONF_SEGMENT_G = "seg_g"

mux_7seg_ns = cg.esphome_ns.namespace("mux_7seg")
Mux7SegComponent = mux_7seg_ns.class_("Mux7SegComponent", cg.PollingComponent)
Mux7SegComponentRef = Mux7SegComponent.operator("ref")

CONFIG_SCHEMA = display.BASIC_DISPLAY_SCHEMA.extend(
    {
        cv.GenerateID(): cv.declare_id(Mux7SegComponent),
        cv.Required(CONF_COMMON_1): pins.gpio_output_pin_schema,
        cv.Required(CONF_COMMON_2): pins.gpio_output_pin_schema,
        cv.Required(CONF_SEGMENT_A): pins.gpio_output_pin_schema,
        cv.Required(CONF_SEGMENT_B): pins.gpio_output_pin_schema,
        cv.Required(CONF_SEGMENT_C): pins.gpio_output_pin_schema,
        cv.Required(CONF_SEGMENT_D): pins.gpio_output_pin_schema,
        cv.Required(CONF_SEGMENT_E): pins.gpio_output_pin_schema,
        cv.Required(CONF_SEGMENT_F): pins.gpio_output_pin_schema,
        cv.Required(CONF_SEGMENT_G): pins.gpio_output_pin_schema,
    }
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await display.register_display(var, config)

    common_1 = await cg.gpio_pin_expression(config[CONF_COMMON_1])
    cg.add(var.set_common_1_pin(common_1))
    common_2 = await cg.gpio_pin_expression(config[CONF_COMMON_2])
    cg.add(var.set_common_2_pin(common_2))
    seg_a = await cg.gpio_pin_expression(config[CONF_SEGMENT_A])
    cg.add(var.set_seg_a_pin(seg_a))
    seg_b = await cg.gpio_pin_expression(config[CONF_SEGMENT_B])
    cg.add(var.set_seg_b_pin(seg_b))
    seg_c = await cg.gpio_pin_expression(config[CONF_SEGMENT_C])
    cg.add(var.set_seg_c_pin(seg_c))
    seg_d = await cg.gpio_pin_expression(config[CONF_SEGMENT_D])
    cg.add(var.set_seg_d_pin(seg_d))
    seg_e = await cg.gpio_pin_expression(config[CONF_SEGMENT_E])
    cg.add(var.set_seg_e_pin(seg_e))
    seg_f = await cg.gpio_pin_expression(config[CONF_SEGMENT_F])
    cg.add(var.set_seg_f_pin(seg_f))
    seg_g = await cg.gpio_pin_expression(config[CONF_SEGMENT_G])
    cg.add(var.set_seg_g_pin(seg_g))

    if CONF_LAMBDA in config:
        lambda_ = await cg.process_lambda(
            config[CONF_LAMBDA], [(Mux7SegComponentRef, "it")], return_type=cg.void
        )
        cg.add(var.set_writer(lambda_))
