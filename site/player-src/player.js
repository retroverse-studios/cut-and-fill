// The Cut & Fill player: 6502.ts's embeddable emulator, Stellerator (MIT,
// Christian Speckner and contributors), with the console's switches as page
// buttons. Taken from Lot & Block's site/player-src, which goes back to Long
// Haul's, Wake Diver's and Deep Six's. Built into ../player/player.js by
// `npm run build`.
//
//   CutFillPlayer.mount({ canvas, rom: 'cut-and-fill.bin', worker: 'player/worker.js',
//                          keys: element, onState: fn, phosphor: 0 to 1 })
//   -> { start(), reset(down), select(down), colour(on), steady(on), sound(on), resize(), stop() }
//
// The cartridge is a 3E: 32K of ROM and RAM of its own, set here rather than
// guessed. Its solid picture draws half its columns each frame, so the
// player blends each frame into the next more than its siblings do
// (PHOSPHOR), as a television's phosphor would.
import * as stelleratorModule from '6502.ts/lib/web/embedded/stellerator/Stellerator';

// The module is CommonJS and bundlers wrap its export in different ways.
function unwrap(m) {
  let v = m;
  while (v && typeof v !== 'function' && 'Stellerator' in v) v = v.Stellerator;
  while (v && typeof v !== 'function' && 'default' in v) v = v.default;
  return v;
}
const Stellerator = unwrap(stelleratorModule);

const VOLUME = 0.5;     // Stellerator's own default
const PHOSPHOR = 0.88;

function mount({ canvas, rom, worker, keys, onState, phosphor }) {
  const s = new Stellerator(canvas, worker, {
    keyboardTarget: keys || document,
    fullscreenViaKeyboard: false,
    pauseViaKeyboard: false,
    resetViaKeyboard: false,
    enableGamepad: true,
    enableTouch: true,
    pauseViaTouch: false,
    fullscreenViaTouch: false,
    tvEmulation: 'composite',
    scalingMode: 'qis',
    phosphorLevel: phosphor === undefined ? PHOSPHOR : phosphor,
    scanlineLevel: 0.15,
    volume: VOLUME,
  });
  const panel = () => s.getControlPanel();
  const say = (state) => onState && onState(state);
  let bytes = null;
  return {
    async start() {
      say('loading');
      if (!bytes) {
        const r = await fetch(rom, { cache: 'no-cache' });
        if (!r.ok) throw new Error(`Could not load ${rom}: ${r.status}`);
        bytes = new Uint8Array(await r.arrayBuffer());
      }
      const state = await s.run(bytes, 'ntsc', { cartridgeType: 'bankswitch_3E' });
      if (state === 'error') throw s.lastError() || new Error('The emulator could not start the game.');
      say('running');
      s.resize();
    },
    // The console's switches. RESET and SELECT are buttons: held while down.
    reset(down) { panel().reset().toggle(down); },
    select(down) { panel().select().toggle(down); },
    // The Colour/B&W switch: colour is green over and gold under, B&W is white.
    colour(on) { panel().color().toggle(on); },
    // The left difficulty switch: B is the solid picture, A the steady one. The emulator's switch reads true for B.
    steady(on) { panel().difficultyPlayer1().toggle(!on); },
    // Sound off sets the volume to nothing; the game plays on as before.
    sound(on) { s.setVolume(on ? VOLUME : 0); },
    resize() { s.resize(); },
    async stop() { await s.stop(); say('stopped'); },
  };
}

window.CutFillPlayer = { mount };
