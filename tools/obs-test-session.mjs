// Local test helpers. The WebSocket dependency and credentials stay outside Git.
import { createRequire } from 'node:module';
import { readFile, writeFile } from 'node:fs/promises';
import { createHash } from 'node:crypto';
import { Buffer } from 'node:buffer';
import { ObsClient } from './obs-client.mjs';

export async function connectTest(root) {
  const Socket = createRequire(`${root}/.local/test-tools/local-test.cjs`)('ws');
  const config = JSON.parse(await readFile(`${root}/.local/obs-test-connection.json`, 'utf8'));
  return new ObsClient(`ws://127.0.0.1:${config.port}`, config.password, Socket).connect();
}

export async function capture(client, root, tag, sourceName = 'KeyCue Machbarkeit') {
  if (!/^[a-zA-Z0-9_-]+$/.test(tag)) throw new Error('Invalid artifact tag');
  const result = await client.request('GetSourceScreenshot', { sourceName, imageFormat: 'png' });
  const bytes = Buffer.from(result.imageData.split(',')[1], 'base64');
  await writeFile(`${root}/.local/integration/${tag}.png`, bytes);
  return { tag, bytes: bytes.length, hash: createHash('sha256').update(bytes).digest('hex') };
}
