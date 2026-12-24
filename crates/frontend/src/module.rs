// Load a versioned component on demand without booting the emulator.
use js_sys::{Function, Object, Reflect, Uint8Array, WebAssembly};
use wasm_bindgen::{JsCast, JsValue};
use wasm_bindgen_futures::JsFuture;

async fn instantiate(id: &str) -> Result<Object, JsValue> {
    let path = emulator_api::REGISTRY
        .iter()
        .find(|core| core.id == id)
        .and_then(|core| core.wasm)
        .ok_or_else(|| JsValue::from_str("Sin módulo"))?;
    let response: web_sys::Response = JsFuture::from(
        web_sys::window()
            .unwrap()
            .fetch_with_str(&format!("/assets/{path}")),
    )
    .await?
    .dyn_into()?;
    if !response.ok() {
        return Err("Error al cargar el módulo".into());
    }
    let bytes = Uint8Array::new(&JsFuture::from(response.array_buffer()?).await?).to_vec();
    let result = JsFuture::from(WebAssembly::instantiate_buffer(&bytes, &Object::new())).await?;
    let instance: WebAssembly::Instance = Reflect::get(&result, &"instance".into())?.dyn_into()?;
    Ok(instance.exports())
}

pub async fn check_rdp() -> Result<(), JsValue> {
    let exports = instantiate("gopher64").await?;
    let f: Function = Reflect::get(&exports, &"rectangle".into())?.dyn_into()?;
    let lower = 0x36000000u32 | (319 << 14) | (239 << 2);
    let value = f.call4(
        &JsValue::UNDEFINED,
        &3.into(),
        &lower.into(),
        &0.into(),
        &2.into(),
    )?;
    if value != JsValue::from((76800u64 << 32) | 28899) {
        return Err("Diferencia con los ciclos de referencia".into());
    }
    Ok(())
}
