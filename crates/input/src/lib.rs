use emulator_api::{InputLayout, PlayerInput};
use serde::{Deserialize, Serialize};

// Same bit order as Gopher64 v1.2.6 src/ui/input_profile.rs.
pub const KEYS: [&str; 18] = [
    "KeyD",
    "KeyA",
    "KeyS",
    "KeyW",
    "Enter",
    "Space",
    "KeyX",
    "KeyZ",
    "KeyL",
    "KeyJ",
    "KeyK",
    "KeyI",
    "KeyE",
    "KeyQ",
    "ArrowRight",
    "ArrowLeft",
    "ArrowDown",
    "ArrowUp",
];
pub const PHONE: [&str; 18] = [
    "", "", "", "", "Start", "L2", "B", "A", "R2", "Select", "X", "Y", "R1", "L1", "right", "left",
    "down", "up",
];
pub const GAMEPAD: [usize; 14] = [15, 14, 13, 12, 9, 6, 1, 0, 7, 8, 2, 3, 5, 4];

/// Standard libretro RetroPad bit order. Shared by NES, SNES, GB/GBC/GBA,
/// Mega Drive, Master System, Game Gear, PC Engine, NGP and WonderSwan.
pub const RETRO_B: u16 = 1 << 0;
pub const RETRO_Y: u16 = 1 << 1;
pub const RETRO_SELECT: u16 = 1 << 2;
pub const RETRO_START: u16 = 1 << 3;
pub const RETRO_UP: u16 = 1 << 4;
pub const RETRO_DOWN: u16 = 1 << 5;
pub const RETRO_LEFT: u16 = 1 << 6;
pub const RETRO_RIGHT: u16 = 1 << 7;
pub const RETRO_A: u16 = 1 << 8;
pub const RETRO_X: u16 = 1 << 9;
pub const RETRO_L: u16 = 1 << 10;
pub const RETRO_R: u16 = 1 << 11;
pub const RETRO_L2: u16 = 1 << 12;
pub const RETRO_R2: u16 = 1 << 13;
pub const RETRO_L3: u16 = 1 << 14;
pub const RETRO_R3: u16 = 1 << 15;

/// Keyboard layout for RetroPad systems: arrows, Z=B, X=A, A=Y, S=X,
/// Q=L, E=R, Enter=Start, Right Shift=Select.
pub const RETRO_KEYS: [&str; 12] = [
    "KeyZ",
    "KeyA",
    "ShiftRight",
    "Enter",
    "ArrowUp",
    "ArrowDown",
    "ArrowLeft",
    "ArrowRight",
    "KeyX",
    "KeyS",
    "KeyQ",
    "KeyE",
];
/// Controller phone labels mapped to RetroPad bits.
pub const RETRO_PHONE: [&str; 16] = [
    "B", "Y", "Select", "Start", "up", "down", "left", "right", "A", "X", "L1", "R1", "L2", "R2",
    "L3", "R3",
];
/// Gamepad button index for every RetroPad bit.
pub const RETRO_GAMEPAD: [usize; 16] =
    [1, 3, 8, 9, 12, 13, 14, 15, 0, 2, 4, 5, 6, 7, 10, 11];

#[derive(Clone, PartialEq, Serialize, Deserialize)]
pub struct Mapping {
    pub source: String,
    pub strength: u8,
    pub deadzone: u8,
}
impl Mapping {
    pub fn port(n: usize) -> Self {
        Self {
            source: if n == 0 {
                "keyboard".into()
            } else {
                format!("phone{n}")
            },
            strength: 80,
            deadzone: 5,
        }
    }
    pub fn digital(&self, names: &[String], mapping: &[&str; 18]) -> PlayerInput {
        let held = |i: usize| !mapping[i].is_empty() && names.iter().any(|k| k == mapping[i]);
        let axis = |i| (held(i) as i8 - held(i + 1) as i8) as f32 * self.strength.min(85) as f32;
        pack(held, axis(14), -axis(16))
    }
    // Gamepad axes use positive down, N64 positive up.
    pub fn gamepad(&self, buttons: &[bool], axes: &[f32]) -> PlayerInput {
        let axis = |i: usize| axes.get(i).copied().unwrap_or_default().clamp(-1., 1.);
        let (x, y) = (axis(0), -axis(1));
        let len = x.hypot(y);
        let dz = self.deadzone.min(99) as f32 / 100.;
        let scale = if len > dz {
            85. * (len - dz) / (len * (1. - dz))
        } else {
            0.
        };
        pack(
            |i| {
                buttons.get(GAMEPAD[i]).copied().unwrap_or(false)
                    || match i {
                        8 => axis(2) > 0.5,
                        9 => axis(2) < -0.5,
                        10 => axis(3) > 0.5,
                        11 => axis(3) < -0.5,
                        _ => false,
                    }
            },
            x * scale,
            y * scale,
        )
    }
    fn retro_mask(&self, held: impl Fn(usize) -> bool) -> u16 {
        (0..16).fold(0u16, |mask, i| mask | ((held(i) as u16) << i))
    }
    pub fn retro_digital(&self, names: &[String]) -> PlayerInput {
        let held = |i: usize| names.iter().any(|k| k == RETRO_PHONE[i]);
        PlayerInput {
            buttons: self.retro_mask(held),
            ..PlayerInput::default()
        }
    }
    pub fn retro_keys(&self, keys: &[String]) -> PlayerInput {
        let buttons = RETRO_KEYS.iter().enumerate().fold(0u16, |mask, (bit, key)| {
            mask | ((keys.iter().any(|k| k == key) as u16) << bit)
        });
        PlayerInput {
            buttons,
            ..PlayerInput::default()
        }
    }
    /// RetroPad buttons plus both analog sticks (used by PlayStation).
    /// libretro analog axes are positive right and positive down.
    pub fn retro_gamepad(&self, buttons: &[bool], axes: &[f32]) -> PlayerInput {
        let axis = |i: usize| axes.get(i).copied().unwrap_or_default().clamp(-1., 1.);
        let pressed = |i: usize| {
            buttons
                .get(RETRO_GAMEPAD[i])
                .copied()
                .unwrap_or(false)
                // Shoulder triggers also work when reported as analog axes.
                || match i {
                    12 => axis(5) > 0.5,
                    13 => axis(4) > 0.5,
                    _ => false,
                }
        };
        let dz = self.deadzone.min(99) as f32;
        let stick = |xi: usize, yi: usize| {
            let raw = axis(xi).hypot(axis(yi));
            if raw <= dz / 100. || raw == 0. {
                return (0i8, 0i8);
            }
            let scale = 100. * (raw - dz / 100.) / (raw * (1. - dz / 100.));
            (
                (axis(xi) / raw * scale).round().clamp(-100., 100.) as i8,
                (axis(yi) / raw * scale).round().clamp(-100., 100.) as i8,
            )
        };
        let (x, y) = stick(0, 1);
        let (rx, ry) = stick(2, 3);
        PlayerInput {
            buttons: self.retro_mask(pressed),
            x,
            y,
            rx,
            ry,
        }
    }
    pub fn digital_for(&self, layout: InputLayout, names: &[String]) -> PlayerInput {
        match layout {
            InputLayout::N64 => self.digital(names, &PHONE),
            _ => self.retro_digital(names),
        }
    }
    pub fn keys_for(&self, layout: InputLayout, keys: &[String]) -> PlayerInput {
        match layout {
            InputLayout::N64 => self.digital(keys, &KEYS),
            _ => self.retro_keys(keys),
        }
    }
    pub fn gamepad_for(
        &self,
        layout: InputLayout,
        buttons: &[bool],
        axes: &[f32],
    ) -> PlayerInput {
        match layout {
            InputLayout::N64 => self.gamepad(buttons, axes),
            InputLayout::RetroPad => self.retro_gamepad(buttons, &[]),
            InputLayout::DualAnalog => self.retro_gamepad(buttons, axes),
        }
    }
}
fn pack(held: impl Fn(usize) -> bool, x: f32, y: f32) -> PlayerInput {
    let buttons = (0..14).fold(0, |b, i| b | ((held(i) as u16) << i));
    let scale = (70. * std::f32::consts::SQRT_2 / x.hypot(y)).min(1.);
    PlayerInput {
        buttons,
        x: (x * scale).round() as i8,
        y: (y * scale).round() as i8,
        ..PlayerInput::default()
    }
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn digital_diagonal_opposites_and_release() {
        let m = Mapping::port(1);
        let mut keys = vec!["up".into(), "right".into(), "A".into()];
        assert_eq!(
            m.digital(&keys, &PHONE),
            PlayerInput {
                buttons: 128,
                x: 70,
                y: 70,
                ..PlayerInput::default()
            }
        );
        keys.push("left".into());
        assert_eq!(m.digital(&keys, &PHONE).x, 0);
        assert_eq!(m.digital(&[], &PHONE), PlayerInput::default());
    }
    #[test]
    fn analog_and_c_stick() {
        let m = Mapping::port(0);
        assert_eq!(
            m.gamepad(&[true], &[0.4, -0.2, 0., -1.]),
            PlayerInput {
                buttons: 2176,
                x: 32,
                y: 16,
                ..PlayerInput::default()
            }
        );
        assert_eq!(m.gamepad(&[], &[0.03, 0.]), PlayerInput::default());
    }
    #[test]
    fn n64_encoding_is_unchanged() {
        let m = Mapping::port(0);
        let input = m.keys_for(InputLayout::N64, &["ArrowUp".into(), "KeyX".into()]);
        assert_eq!(input.buttons, 1 << 6);
        assert_eq!((input.x, input.y), (0, 80));
    }
    #[test]
    fn retropad_maps_keyboard_phone_and_gamepad() {
        let m = Mapping::port(0);
        let keys = m.retro_keys(&["KeyX".into(), "KeyZ".into(), "ShiftRight".into(), "Enter".into(), "ArrowUp".into(), "ArrowLeft".into()]);
        assert_eq!(keys.buttons, RETRO_A | RETRO_B | RETRO_SELECT | RETRO_START | RETRO_UP | RETRO_LEFT);
        let phone = m.retro_digital(&["A".into(), "B".into(), "L1".into(), "R1".into(), "Start".into(), "down".into()]);
        assert_eq!(phone.buttons, RETRO_A | RETRO_B | RETRO_L | RETRO_R | RETRO_START | RETRO_DOWN);
        assert_eq!((phone.x, phone.y), (0, 0));
        let gamepad = m.retro_gamepad(&[true, true, false, false, false, false, false, false, true, true], &[0.5, 0.]);
        assert_eq!(gamepad.buttons, RETRO_A | RETRO_B | RETRO_SELECT | RETRO_START);
        assert!(gamepad.x > 0);
    }
    #[test]
    fn dual_analog_produces_left_stick() {
        let m = Mapping::port(0);
        let input = m.retro_gamepad(&[false; 10], &[0.0, -0.8]);
        assert_eq!(input.buttons, 0);
        assert!(input.y < -60, "libretro Y is positive down");
        let right = m.retro_gamepad(&[], &[0.0, 0.0, 0.6, 0.8]);
        assert!(right.rx > 50 && right.ry > 60);
        assert_eq!(m.gamepad_for(InputLayout::RetroPad, &[], &[0.9, 0.9, 0.9, 0.9]).x, 0);
        assert_eq!(m.gamepad_for(InputLayout::RetroPad, &[], &[0.9, 0.9]).rx, 0);
    }
}
