The purpose of the project is to create an efficient, fast and lightweight way for delivering SMS messages from ordinary mobile networks to VoIP users.

  All VoIP phone stations have mobile bridge devices. These devices have to be remote from VoIP station. Most of these bridges have the ability to send and receive SMS messages. The problem is that historically VoIP protocols do not support transfer text messages.

  We are using one of the most popular VoIP stations, Asterisk. The VoIP-to-mobile bridge we use is Yeastar TG100. These bridges are also Asterisk inside. Communication protocols between Asterisk stations are SIP and IAX. The SIP is very inconvenient for communication in case at least one side is behind NAT. The IAX is the NAT friendly protocol. So, we use IAX but this protocol doesn’t support text messages. Also TG100 bridge does not support the transfer SMS from mobile to SIP text messages.

  The first phase of the project is to resolve the problem of delivering SMS text messages received from mobile networks by TG100 to users.
  
  The way to deliver is to receive text messages by API from Yeastar TG100 then to deliver by email to the recipient.

  The project uses C language as it generates very fast and lightweight binary code.

  The main concept at the moment is to have 2 parts. 

  The first part is processes which connect to TG100 API by IP TCP protocol. Wait for the text message and receive it. Then with minimal time send it to the queue and back to wait for the next message. This provides a very small time gap when the process does not receive info from TCP channel and minimise risk of overflow TCP buffers in case massive SMS messages will be received.

  The second part is to read messages from the queue and send it as an email to users.


