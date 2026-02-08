module Control.Firmware.App.Demo (demoSpec) where
import Language.Copilot (Spec, Stream, Int32, Bool, trigger, arg, ($), (++), (+), mod, (==), Num ((*)))

demoSpec :: Spec
demoSpec = do
  trigger "trigger1" (even nats) [arg nats, arg $ odd nats]
  trigger "trigger2" (odd nats) [arg nats, arg $ product nats nats]

nats :: Stream Int32
nats = [0] ++ (1 + nats)

even :: Stream Int32 -> Stream Bool
even x = x `mod` 2 == 0

odd :: Stream Int32 -> Stream Bool
odd x = x `mod` 2 == 1

product :: Stream Int32 -> Stream Int32 -> Stream Int32
product x y = x * y
