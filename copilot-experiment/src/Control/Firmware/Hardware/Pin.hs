module Control.Firmware.Hardware.Pin (Pin(Pin)) where

import Language.Copilot
  ( Int32,
    Spec,
    Stream,
    arg,
    interpret,
    mod,
    reify,
    trigger,
    ($),
    (*),
    (+),
    (++),
    (==),
    (&&),
    not,
    Word8,
    Typed (typeOf),
    Struct (typeName, toValues), Value(Value), Type(Struct, Word8), Field(Field),
  )
import Prelude (Bool (False, True), IO)

data Pin = Pin Word8

instance Struct Pin where
  typeName _ = "hal_pin_t"
  toValues (Pin p) = [Value Word8 (Field @"word8" p)]


instance Typed Pin where
  typeOf = Struct (Pin 0)
