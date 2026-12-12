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
  // (/x and /ja/x), so that both are indexed.
  transformHead({ pageData }) {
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
    ]
  },
  head: [
    ['link', { rel: 'icon', href: '/brand/icon.svg', type: 'image/svg+xml' }],
    ['link', { rel: 'apple-touch-icon', href: '/brand/apple-touch-icon.png' }],
    // The card shown when a page is shared on X, Slack, etc.
    ['meta', { property: 'og:image', content: `${site}/brand/social-preview.png` }],
    ['meta', { name: 'twitter:card', content: 'summary_large_image' }],
    // Chooses the language on the first visit and remembers the language the
    // visitor switches to. Shared with the Javadoc (see language.js).
    ['script', { src: '/language.js' }],
  ],

  themeConfig: {
    // The logo already contains the name "Hagane COBOL.", so the title text is hidden.
    logo: { light: '/brand/logo.svg', dark: '/brand/logo-dark.svg', alt: 'Hagane COBOL' },
    siteTitle: false,
    socialLinks: [{ icon: 'github', link: repo }],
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
            text: 'Installation',
            items: [
              { text: 'Linux', link: '/guide/linux' },
              { text: 'Windows', link: '/guide/windows' },
              { text: 'Docker', link: '/guide/docker' },
            ],
          },
          {
            text: 'Guide',
            items: [{ text: 'Usage', link: '/guide/usage' }],
          },
        ],
        footer: {
          message: 'libcobj is released under the LGPL v3. Other parts are released under the GPL v3.',
        },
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
            text: 'インストール',
            items: [
              { text: 'Linux', link: '/ja/guide/linux' },
              { text: 'Windows', link: '/ja/guide/windows' },
              { text: 'Docker', link: '/ja/guide/docker' },
            ],
          },
          {
            text: 'ガイド',
            items: [{ text: '使い方', link: '/ja/guide/usage' }],
          },
        ],
        footer: {
          message: 'libcobjはLGPL v3、それ以外はGPL v3の下で配布されています。',
        },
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
