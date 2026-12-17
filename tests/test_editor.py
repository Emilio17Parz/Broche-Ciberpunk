"""Real Chromium rendering and browser interactions; API responses simulated."""
from pathlib import Path
import json, tempfile, os
from playwright.sync_api import sync_playwright
ROOT=Path(__file__).resolve().parents[1]
HTML=(ROOT/'docs/index.html').read_text(encoding='utf-8')
DEFAULT={"v":1,"scene":"stars","text":"HOLA","fg":"#fff0a5","bg":"#141331","speed":5,"brightness":40,"size":2,"motion":"scroll","rotate":0}
with sync_playwright() as p:
    browser=p.chromium.launch(headless=True, executable_path=os.environ.get("CHROMIUM_PATH"), args=["--no-sandbox"])
    page=browser.new_page(viewport={"width":390,"height":844}, accept_downloads=True)
    errors=[]
    page.on("pageerror",lambda err:errors.append(str(err)))
    page.route("https://cyberclip.example/**", lambda route: route.fulfill(status=200,content_type="text/html",body=HTML))
    page.goto("https://cyberclip.example/")
    assert page.locator(".tile").count()==14
    assert page.locator("#apply").is_disabled()
    for i in range(14):
        page.locator(".tile").nth(i).click()
        assert page.locator(".tile.selected").count()==1
    page.locator("#message").fill("¡Hola corazón!");page.locator("#message").blur()
    assert page.locator("#message").input_value()=="?Hola corazon!"
    page.locator("#speed").fill("8");page.locator("#size").select_option("3")
    page.locator("#pause").click();assert page.locator("#pause").inner_text()=="Continuar"
    with page.expect_download() as event: page.locator("#export").click()
    download=event.value
    data=json.loads(Path(download.path()).read_text(encoding='utf-8'))
    assert data["speed"]==8 and data["size"]==3 and data["scene"]=="text"
    with tempfile.TemporaryDirectory() as td:
        path=Path(td)/"saved.json";path.write_text(json.dumps(DEFAULT))
        page.locator("#file").set_input_files(str(path))
        page.wait_for_function("document.querySelector('#message').value === 'HOLA'")
        path.write_text(json.dumps({**DEFAULT,"speed":99}))
        page.locator("#file").set_input_files(str(path))
        page.wait_for_function("document.querySelector('#feedback').textContent.includes('no válida')")
    assert page.evaluate("document.documentElement.scrollWidth <= innerWidth")
    assert page.locator("#screen").evaluate("(el)=>el.getContext('2d').getImageData(0,0,1,1).data[3]") == 255
    page.screenshot(path=str(Path(tempfile.gettempdir())/"cyberclip-mobile.png"),full_page=True)
    received=[]
    def serve(route):
        req=route.request
        if req.url.endswith("/api/status"):
            route.fulfill(status=200,content_type="application/json",body=json.dumps({"token":"test-token","displayReady":True,"config":DEFAULT}))
        elif req.url.endswith("/api/config"):
            received.append((req.headers,req.post_data_json));route.fulfill(status=200,content_type="application/json",body='{"ok":true}')
        else:route.fulfill(status=200,content_type="text/html",body=HTML)
    page.route("http://192.168.4.1/**",serve)
    page.goto("http://192.168.4.1/")
    page.wait_for_function("!document.querySelector('#apply').disabled")
    assert page.locator("#message").input_value()=="HOLA"
    page.locator("#message").fill("REGALO");page.locator("#apply").click()
    page.wait_for_function("document.querySelector('#feedback').textContent.includes('confirmada')")
    assert received[-1][1]["text"]=="REGALO"
    assert received[-1][0]["x-clip-token"]=="test-token"
    page.set_viewport_size({"width":1280,"height":900})
    page.locator(".tile").first.click()
    page.screenshot(path=str(Path(tempfile.gettempdir())/"cyberclip-desktop.png"),full_page=True)
    assert not errors,errors
    print("PASS: 14 presets, selection, text conversion, sliders, pause, JSON export/import, invalid import, mobile overflow, canvas render, simulated Wi-Fi load/apply and token, desktop render")
    browser.close()
