
// initializing Senderlist by flash-values - or, if not present, by defaults
void setup_senderList()
{
  sender.begin("senderlist", false);

  strlcpy(stationlist[0].name, sender.getString("n1", "NDR2 Niedersachsen").c_str(), sizeof(stationlist[0].name));
  strlcpy(stationlist[0].url, sender.getString("u1", "http://icecast.ndr.de/ndr/ndr2/niedersachsen/mp3/128/stream.mp3").c_str(), sizeof(stationlist[0].url));
  strlcpy(stationlist[1].name, sender.getString("n2", "NDR1 Hannover").c_str(), sizeof(stationlist[1].name));
  strlcpy(stationlist[1].url, sender.getString("u2", "http://icecast.ndr.de/ndr/ndr1niedersachsen/hannover/mp3/128/stream.mp3").c_str(), sizeof(stationlist[1].url));
  strlcpy(stationlist[2].name, sender.getString("n3", "WDR1").c_str(), sizeof(stationlist[2].name));
  strlcpy(stationlist[2].url, sender.getString("u3", "http://wdr-1live-live.icecast.wdr.de/wdr/1live/live/mp3/128/stream.mp3").c_str(), sizeof(stationlist[2].url));
  strlcpy(stationlist[3].name, sender.getString("n4", "WDR COSMO").c_str(), sizeof(stationlist[3].name));
  strlcpy(stationlist[3].url, sender.getString("u4", "http://wdr-cosmo-live.icecast.wdr.de/wdr/cosmo/live/mp3/128/stream.mp3").c_str(), sizeof(stationlist[3].url));
  strlcpy(stationlist[4].name, sender.getString("n5", "SWR3").c_str(), sizeof(stationlist[4].name));
  strlcpy(stationlist[4].url, sender.getString("u5", "http://liveradio.swr.de/sw282p3/swr3/play.mp3").c_str(), sizeof(stationlist[4].url));
  strlcpy(stationlist[5].name, sender.getString("n6", "Deutschlandfunk").c_str(), sizeof(stationlist[5].name));
  strlcpy(stationlist[5].url, sender.getString("u6", "http://st01.sslstream.dlf.de/dlf/01/128/mp3/stream.mp3").c_str(), sizeof(stationlist[5].url));
  strlcpy(stationlist[6].name, sender.getString("n7", "Bayern3").c_str(), sizeof(stationlist[6].name));
  strlcpy(stationlist[6].url, sender.getString("u7", "http://dispatcher.rndfnk.com/br/br3/live/mp3/low").c_str(), sizeof(stationlist[6].url));
  strlcpy(stationlist[7].name, sender.getString("n8", "Hessen3").c_str(), sizeof(stationlist[7].name));
  strlcpy(stationlist[7].url, sender.getString("u8", "http://dispatcher.rndfnk.com/hr/hr3/live/mp3/high").c_str(), sizeof(stationlist[7].url));
  strlcpy(stationlist[8].name, sender.getString("n9", "Antenne Bayern").c_str(), sizeof(stationlist[8].name));
  strlcpy(stationlist[8].url, sender.getString("u9", "http://stream.antenne.de/antenne").c_str(), sizeof(stationlist[8].url));
  strlcpy(stationlist[9].name, sender.getString("n10", "Radio 1A Rock").c_str(), sizeof(stationlist[9].name));
  strlcpy(stationlist[9].url, sender.getString("u10", "http://stream.1a-webradio.de/saw-rock/").c_str(), sizeof(stationlist[9].url));
  strlcpy(stationlist[10].name, sender.getString("n11", "Neue Deutsche Welle").c_str(), sizeof(stationlist[10].name));
  strlcpy(stationlist[10].url, sender.getString("u11", "http://streams.80s80s.de/ndw/mp3-192/streams.80s80s.de/").c_str(), sizeof(stationlist[10].url));
  strlcpy(stationlist[11].name, sender.getString("n12", "Bayern Klassik").c_str(), sizeof(stationlist[11].name));
  strlcpy(stationlist[11].url, sender.getString("u12", "http://dispatcher.rndfnk.com/br/brklassik/live/mp3/low").c_str(), sizeof(stationlist[11].url));
  strlcpy(stationlist[12].name, sender.getString("n13", "MDR").c_str(), sizeof(stationlist[12].name));
  strlcpy(stationlist[12].url, sender.getString("u13", "http://mdr-284280-1.cast.mdr.de/mdr/284280/1/mp3/high/stream.mp3").c_str(), sizeof(stationlist[12].url));
  strlcpy(stationlist[13].name, sender.getString("n14", "N-JOY").c_str(), sizeof(stationlist[13].name));
  strlcpy(stationlist[13].url, sender.getString("u14", "http://icecast.ndr.de/ndr/njoy/live/mp3/128/stream.mp3").c_str(), sizeof(stationlist[13].url));
  strlcpy(stationlist[14].name, sender.getString("n15", "RBB").c_str(), sizeof(stationlist[14].name));
  strlcpy(stationlist[14].url, sender.getString("u15", "http://dispatcher.rndfnk.com/rbb/rbb888/live/mp3/mid").c_str(), sizeof(stationlist[14].url));
  strlcpy(stationlist[15].name, sender.getString("n16", "WDR3").c_str(), sizeof(stationlist[15].name));
  strlcpy(stationlist[15].url, sender.getString("u16", "http://wdr-wdr3-live.icecastssl.wdr.de/wdr/wdr3/live/mp3/128/stream.mp3").c_str(), sizeof(stationlist[15].url));
  strlcpy(stationlist[16].name, sender.getString("n17", "WDR 2").c_str(), sizeof(stationlist[16].name));
  strlcpy(stationlist[16].url, sender.getString("u17", "http://wdr-wdr2-aachenundregion.icecastssl.wdr.de/wdr/wdr2/aachenundregion/mp3/128/stream.mp3").c_str(), sizeof(stationlist[16].url));
  strlcpy(stationlist[17].name, sender.getString("n18", "NRW Rockradio").c_str(), sizeof(stationlist[17].name));
  strlcpy(stationlist[17].url, sender.getString("u18", "http://rnrw.cast.addradio.de/rnrw-0182/deinrock/high/stream.mp3").c_str(), sizeof(stationlist[17].url));
  strlcpy(stationlist[18].name, sender.getString("n19", "NRW 90er").c_str(), sizeof(stationlist[18].name));
  strlcpy(stationlist[18].url, sender.getString("u19", "http://rnrw.cast.addradio.de/rnrw-0182/dein90er/high/stream.mp3").c_str(), sizeof(stationlist[18].url));
  strlcpy(stationlist[19].name, sender.getString("n20", "Rock Antenne").c_str(), sizeof(stationlist[19].name));
  strlcpy(stationlist[19].url, sender.getString("u20", "http://stream.rockantenne.de/rockantenne/stream/mp3").c_str(), sizeof(stationlist[19].url));
  
}
