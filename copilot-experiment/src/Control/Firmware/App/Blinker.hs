module Control.Firmware.App.Blinker (ledOn, ledBlink) where

import Control.Firmware.Hardware.Pin (Pin(Pin))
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
import Prelude (Bool (False, True))
import Control.Firmware.Combinators (of_, startup, risingEdge, on, fallingEdge, off)

ledOn :: Pin -> Spec
ledOn ledPin = do
  let ledPinStream :: Stream Pin = of_ ledPin
  trigger "hal_gpio_set_output" startup [arg ledPinStream]
  trigger "hal_gpio_set" (risingEdge ledState) [arg ledPinStream, arg on]
  where
    -- Always on.
    ledState :: Stream Bool
    ledState = [True] ++ ledState

ledBlink :: Pin -> Spec
ledBlink ledPin = do
  let pinStream = of_ ledPin
  trigger "hal_gpio_set_output" startup [arg pinStream]
  trigger "hal_gpio_set" (risingEdge ledState) [arg pinStream, arg on]
  trigger "hal_gpio_set" (fallingEdge ledState) [arg pinStream, arg off]

  where
    ledState :: Stream Bool
    ledState = [True, False] ++ ledState
