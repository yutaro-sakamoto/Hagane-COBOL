import { defineConfig } from 'vitepress'

const repo = 'https://github.com/yutaro-sakamoto/Hagane-COBOL'
const site = 'https://haganecobol.org'

// The site is served from https://haganecobol.org/
export default defineConfig({
  title: 'Hagane COBOL',
  base: '/',
  cleanUrls: true,
  // The Javadoc of libcobj is copied into /javadoc/libcobj/ (English) and
  // /ja/javadoc/libcobj/ (Japanese) after the build.
  ignoreDeadLinks: [/\/javadoc\//],
  lastUpdated: false,
  // Files in public/ (such as brand/README.md) are served as they are, not as pages.
  srcExclude: ['public/**'],
  // Tell search engines that each page has an English and a Japanese version
  // (/x and /ja/x), so that both are indexed. Also describe the page for the
  // card shown when it is shared on X, Slack, etc.
  transformHead({ pageData, title, description }) {
    if (pageData.isNotFound) {
      return []
    }
    const path = pageData.relativePath
      .replace(/^ja\//, '')
      .replace(/(^|\/)index\.md$/, '$1')
      .replace(/\.md$/, '')
    return [
      ['link', { rel: 'alternate', hreflang: 'en', href: `${site}/${path}` }],
      ['link', { rel: 'alternate', hreflang: 'ja', href: `${site}/ja/${path}` }],
      ['link', { rel: 'alternate', hreflang: 'x-default', href: `${site}/${path}` }],
      ['meta', { property: 'og:title', content: title }],
      ['meta', { property: 'og:description', content: description }],
      ['meta', { property: 'og:url', content: `${site}/${pageData.relativePath.startsWith('ja/') ? 'ja/' : ''}${path}` }],
    ]
  },
  head: [
    ['link', { rel: 'icon', href: '/brand/icon.svg', type: 'image/svg+xml' }],
    ['link', { rel: 'apple-touch-icon', href: '/brand/apple-touch-icon.png' }],
    // The card shown when a page is shared on X, Slack, etc. The title,
    // description and URL of each page are added in transformHead.
    ['meta', { property: 'og:type', content: 'website' }],
    ['meta', { property: 'og:site_name', content: 'Hagane COBOL' }],
    ['meta', { property: 'og:image', content: `${site}/brand/social-preview.png` }],
    ['meta', { property: 'og:image:width', content: '1280' }],
    ['meta', { property: 'og:image:height', content: '640' }],
    ['meta', { property: 'og:image:alt', content: 'Hagane COBOL logo' }],
    ['meta', { name: 'twitter:card', content: 'summary_large_image' }],
    // Chooses the language on the first visit and remembers the language the
    // visitor switches to. Shared with the Javadoc (see language.js).
    ['script', { src: '/language.js' }],
  ],

  themeConfig: {
    // The logo already contains the name "Hagane COBOL.", so the title text is hidden.
    logo: { light: '/brand/logo.svg', dark: '/brand/logo-dark.svg', alt: 'Hagane COBOL' },
    siteTitle: false,
    socialLinks: [
      { icon: 'github', link: repo },
      { icon: 'x', link: 'https://x.com/HaganeCOBOL' },
    ],
    search: { provider: 'local' },
  },

  locales: {
    root: {
      label: 'English',
      lang: 'en',
      description: 'A COBOL compiler that translates COBOL programs to Java programs',
      themeConfig: {
        nav: [
          { text: 'Get Started', link: '/guide/linux', activeMatch: '/guide/' },
          { text: 'Javadoc', link: '/javadoc/libcobj/index.html', target: '_self' },
          { text: 'Releases', link: `${repo}/releases` },
        ],
        sidebar: [
          {
            text: 'Try It',
            items: [{ text: 'In your browser', link: '/guide/codespaces' }],
          },
          {
            text: 'Installation',
            items: [
              { text: 'Linux', link: '/guide/linux' },
              { text: 'Windows', link: '/guide/windows' },
              { text: 'Docker', link: '/guide/docker' },
            ],
          },
          {
            text: 'Guide',
            items: [
              { text: 'Usage', link: '/guide/usage' },
              { text: 'Run on AWS', link: '/guide/aws' },
            ],
          },
        ],
      },
    },
    ja: {
      label: '日本語',
      lang: 'ja',
      link: '/ja/',
      description: 'COBOLプログラムをJavaプログラムに変換するCOBOLコンパイラ',
      themeConfig: {
        nav: [
          { text: 'はじめる', link: '/ja/guide/linux', activeMatch: '/ja/guide/' },
          { text: 'Javadoc', link: '/ja/javadoc/libcobj/index.html', target: '_self' },
          { text: 'リリース', link: `${repo}/releases` },
        ],
        sidebar: [
          {
            text: '試す',
            items: [{ text: 'ブラウザで試す', link: '/ja/guide/codespaces' }],
          },
          {
            text: 'インストール',
            items: [
              { text: 'Linux', link: '/ja/guide/linux' },
              { text: 'Windows', link: '/ja/guide/windows' },
              { text: 'Docker', link: '/ja/guide/docker' },
            ],
          },
          {
            text: 'ガイド',
            items: [
              { text: '使い方', link: '/ja/guide/usage' },
              { text: 'AWSで動かす', link: '/ja/guide/aws' },
            ],
          },
        ],
        outline: { label: '目次' },
        docFooter: { prev: '前のページ', next: '次のページ' },
        darkModeSwitchLabel: '外観',
        sidebarMenuLabel: 'メニュー',
        returnToTopLabel: 'トップに戻る',
        langMenuLabel: '言語',
      },
    },
  },
})
