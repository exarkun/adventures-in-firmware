{-# LANGUAGE NoImplicitPrelude #-}

module Main (main) where

import Control.Firmware.App.Blinker (ledBlink, ledOn)
import Control.Firmware.App.Demo (demoSpec)
import Control.Firmware.Hardware.Pin (Pin (Pin))
import Copilot.Compile.C99 (compile)
import Language.Copilot (interpret, reify)
import Prelude (IO)

main :: IO ()
main = do
  interpret 10 demoSpec
  demoSpec' <- reify demoSpec
  compile "copilot-build/monitor" demoSpec'

  let ledOnSpec = ledOn (Pin 1)
  interpret 10 ledOnSpec
  ledOn' <- reify ledOnSpec
  compile "copilot-build/on" ledOn'

  let ledBlinkSpec = ledBlink (Pin 1)
  interpret 10 ledBlinkSpec
  ledBlink' <- reify ledBlinkSpec
  compile "copilot-build/blink" ledBlink'
