from dataclasses import dataclass


@dataclass
class Field:
    isSelectable: bool
    isDiscrete: bool
    label: str
    name: str = ""


class FieldDefinitions:
    def __init_subclass__(cls, **kwargs):
        super().__init_subclass__(**kwargs)
        for key, value in cls.__dict__.items():
            if isinstance(value, Field):
                value.name = key
