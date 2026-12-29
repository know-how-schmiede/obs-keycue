// Authenticated OBS WebSocket v5 test client; pass an installed WebSocket class.
import { createHash, randomUUID } from 'node:crypto';

export class ObsClient {
  constructor(url, password, Socket) {
    this.url = url;
    this.password = password;
    this.Socket = Socket;
    this.pending = new Map();
  }
  connect() {
    return new Promise((resolve, reject) => {
      const timeout = setTimeout(() => reject(new Error('OBS handshake timeout')), 10000);
      this.socket = new this.Socket(this.url);
      this.socket.addEventListener('error', () => { clearTimeout(timeout); reject(new Error('OBS connection failed')); });
      this.socket.addEventListener('message', event => {
        const message = JSON.parse(String(event.data));
        if (message.op === 0) {
          const identity = { rpcVersion: 1, eventSubscriptions: 0 };
          if (message.d.authentication) {
            const hash = value => createHash('sha256').update(value).digest('base64');
            identity.authentication = hash(hash(this.password + message.d.authentication.salt) + message.d.authentication.challenge);
          }
          this.socket.send(JSON.stringify({ op: 1, d: identity }));
        } else if (message.op === 2) { clearTimeout(timeout); resolve(this); }
        else if (message.op === 7) {
          const request = this.pending.get(message.d.requestId);
          if (!request) return;
          this.pending.delete(message.d.requestId);
          clearTimeout(request.timeout);
          if (message.d.requestStatus.result) request.resolve(message.d.responseData ?? {});
          else request.reject(new Error(`${message.d.requestType}: ${message.d.requestStatus.comment ?? message.d.requestStatus.code}`));
        }
      });
      this.socket.addEventListener('close', event => {
        clearTimeout(timeout);
        reject(new Error(`OBS WebSocket closed (${event.code})`));
        for (const request of this.pending.values()) { clearTimeout(request.timeout); request.reject(new Error('OBS connection closed')); }
        this.pending.clear();
      });
    });
  }
  request(requestType, requestData = {}) {
    return new Promise((resolve, reject) => {
      const requestId = randomUUID();
      const timeout = setTimeout(() => { this.pending.delete(requestId); reject(new Error(`OBS request timeout: ${requestType}`)); }, 10000);
      this.pending.set(requestId, { resolve, reject, timeout });
      this.socket.send(JSON.stringify({ op: 6, d: { requestType, requestId, requestData } }));
    });
  }
  close() { this.socket?.close(); }
}
