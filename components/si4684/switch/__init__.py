from esphome.components import switch
import esphome.config_validation as cv
import esphome.codegen as cg
from esphome.const import CONF_ID, CONF_TYPE
from .. import si4684_ns, CONF_SI4684_ID, SI4684

DEPENDENCIES = ["si4684"]

SI4684Switch = si4684_ns.class_("SI4684Switch", switch.Switch, cg.Component)
SwitchType = si4684_ns.enum("SwitchType")

SWITCH_TYPE = {
    "MUTE": SwitchType.MUTE,
    "MONO": SwitchType.MONO,
    "SOFT_MUTE": SwitchType.SOFT_MUTE,
    "STEREO_NOISE_CANCELING": SwitchType.STEREO_NOISE_CANCELING,
    "HIGH_CUT_CONTROL": SwitchType.HIGH_CUT_CONTROL,
}


CONFIG_SCHEMA = cv.All(
    switch.switch_schema(SI4684Switch)
    .extend(
        {
            cv.GenerateID(): cv.declare_id(SI4684Switch),
            cv.GenerateID(CONF_SI4684_ID): cv.use_id(SI4684),
            cv.Required(CONF_TYPE): cv.enum(SWITCH_TYPE, upper=True),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await switch.register_switch(var, config)
    parent = await cg.get_variable(config[CONF_SI4684_ID])
    cg.add(var.set_parent(parent))
    cg.add(var.set_type(config[CONF_TYPE]))
