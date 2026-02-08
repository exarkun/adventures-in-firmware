{-# LANGUAGE NoImplicitPrelude #-}

module Main (main) where

import Copilot.Compile.C99 (compile)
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

main :: IO ()
main = do
  interpret 10 demoSpec
  demoSpec' <- reify demoSpec
  compile "copilot-build/monitor" demoSpec'

  let ledOnSpec = ledOn $ Pin 1
  interpret 10 ledOnSpec
  ledOn' <- reify ledOnSpec
  compile "copilot-build/on" ledOn'

  let ledBlinkSpec = ledBlink $ Pin 1
  interpret 10 ledBlinkSpec
  ledBlink' <- reify ledBlinkSpec
  compile "copilot-build/blink" ledBlink'

demoSpec :: Spec
demoSpec = do
  trigger "trigger1" (even nats) [arg nats, arg $ odd nats]
  trigger "trigger2" (odd nats) [arg nats, arg $ product nats nats]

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

of_ :: Typed a => a -> Stream a
of_ a = result
  where
    result = [a] ++ result

startup :: Stream Bool
startup = [True] ++ off

on :: Stream Bool
on = of_ True

off :: Stream Bool
off = of_ False

risingEdge :: Stream Bool -> Stream Bool
risingEdge isTrue = switchedToTrue
  where
    switchedToTrue :: Stream Bool
    switchedToTrue = not wasTrue && isTrue

    wasTrue :: Stream Bool
    wasTrue = [False] ++ isTrue

fallingEdge :: Stream Bool -> Stream Bool
fallingEdge isTrue = switchedToFalse
  where
    switchedToFalse :: Stream Bool
    switchedToFalse = wasTrue && not isTrue

    wasTrue :: Stream Bool
    wasTrue = [False] ++ isTrue

nats :: Stream Int32
nats = [0] ++ (1 + nats)

even :: Stream Int32 -> Stream Bool
even x = x `mod` 2 == 0

odd :: Stream Int32 -> Stream Bool
odd x = x `mod` 2 == 1

product :: Stream Int32 -> Stream Int32 -> Stream Int32
product x y = x * y

data Pin = Pin Word8

instance Struct Pin where
  typeName _ = "hal_pin_t"
  toValues (Pin p) = [Value Word8 (Field @"word8" p)]


instance Typed Pin where
  typeOf = Struct (Pin 0)
