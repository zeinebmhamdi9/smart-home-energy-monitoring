if (msg.consumption) {
    try {

        var b64 = msg.consumption;

        var alphabet =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

        b64 = b64.replace(/=/g, "");

        var raw = "";
        var buffer = 0;
        var bits = 0;

        for (var i = 0; i < b64.length; i++) {

            var idx = alphabet.indexOf(b64.charAt(i));

            buffer = (buffer << 6) | idx;

            bits += 6;

            if (bits >= 8) {

                bits -= 8;

                var chr = (buffer >> bits) & 0xFF;

                raw += String.fromCharCode(chr);

                buffer &= (1 << bits) - 1;
            }
        }

        var decryptedText = "";

        var keyChar = 'K'.charCodeAt(0);

        for (var k = 0; k < raw.length; k++) {

            decryptedText += String.fromCharCode(
                raw.charCodeAt(k) ^ keyChar
            );
        }

        msg.consumption = parseFloat(decryptedText);

    } catch (e) {

        msg.consumption = 0;
    }
}

return {
    msg: msg,
    metadata: metadata,
    msgType: msgType
};