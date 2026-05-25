msg.chat_id = "6815058804";

msg.text =
" Alerte Smart Home :\n" +
"Consommation élevée détectée : " +
msg.consumption +
" W";

return {
    msg: msg,
    metadata: metadata,
    msgType: msgType
};